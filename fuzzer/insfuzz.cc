#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <assert.h>
#include <sys/stat.h>
#include <sys/types.h>

#include <map>
#include <tuple>
#include <list>
#include <vector>
#include <string>
#include <iterator>
#include <set>
#include <unordered_map>

#include "disasm.h"
#include "xstring.h"
#include "util.h"
#include "arch.h"
#include "log.h"
#include "taintrules.h"
#include "iface_ptrace.h"
#include "insfuzz.h"

#define SMUDGE_FIFO_NAME  "/tmp/smudge_insfuzz_"

struct trace_t {
  int fuzz_op;
  int fuzz_bit;
  std::string insn;
  std::vector<Operand> ops;
  state_t state_pre;
  state_t state_post;
};

observations_map_t observations;
insn_predicates_t  predicates;
insn_history_t     insn_history;
std::map<std::string, insn_props_t> insn_str2props;
std::map<insn_descriptor_t, insn_props_t> insn_descr2props;
std::map<insn_descriptor_t, std::list<std::string> > insn_descr2bytes;

uintptr_t analyzer_mmap   = 0;
uintptr_t analyzer_munmap = 0;

static int force_halt = 0;


static void
catch_sigint(int sig)
{
  force_halt++;
  if(force_halt > 1) exit(1);
}

/******************************************************************************
 *                                   Parent                                   *
 *      Inject state and instructions into the child and observe effects      *
 *                    Child is implemented in analyzer-*.s                    *
 ******************************************************************************/

static int
randomize_gpregs(std::string &insn, state_t *state, int pid, unsigned round)
{
  std::unordered_map<unsigned, gpreg_t> r;

  r = gpreg_defaults;
  for(auto &kv: r) {
    if(kv.first == PC_REG || kv.first == SP_REG || kv.first == FLAGS_REG) continue;

    kv.second = fast_rand64_seq(round);
    verbose(5, "\t\t%s = 0x%jx", gpreg_names[arch_gpreg_idx(kv.first)], kv.second);
  }

  return arch_set_gpregs(state, r, pid);
}


static int
randomize_spreg(std::string &insn, state_t *state, int pid, unsigned round)
{
  gpreg_t r;
  uint64_t rnd;

  r = arch_get_gpreg_val(state, SP_REG);

  /* Introduce just a little randomness into the stack pointer
   * to prevent lea from sp-relative addresses from producing a
   * constant result */
  rnd = fast_rand64() % 3;
  if     (rnd == 1) r += sizeof(memval_t);
  else if(rnd == 2) r -= sizeof(memval_t);

  if(rnd != 0) {
    if(arch_put_gpreg(state, SP_REG, r, pid) < 0) return -1;
    verbose(5, "\t\t%s = 0x%jx", gpreg_names[arch_gpreg_idx(SP_REG)], r);
  }

  return 0;
}


static int
randomize_flags(state_t *state, int pid, unsigned round)
{
  gpreg_t r;

  r = arch_get_gpreg_val(state, FLAGS_REG);
  r ^= (fast_rand64_seq(round) & FLAGS_MASK);

  verbose(5, "\t\t%s = 0x%jx", gpreg_names[arch_gpreg_idx(FLAGS_REG)], r);

  return arch_put_gpreg(state, FLAGS_REG, r, pid);
}


static int
randomize_tos(state_t *state, std::vector<Operand> &ops, int pid, unsigned round)
{
  memval_t r;

  for(auto &op: ops) {
    if(op.type != Operand::OP_TYPE_TOS) continue;

    r = fast_rand64_seq(round);
    if(arch_put_tos(state, op.stack_offset, r, pid) < 0) return -1;
    verbose(5, "\t\t%s = 0x%jx", op.to_str().c_str(), r);
  }

  return 0;
}


static int
randomize_memops(state_t *state, std::vector<Operand> &ops, 
                 int pid, unsigned round)
{
  memval_t r;

  for(auto &op: ops) {
    if(op.type != Operand::OP_TYPE_MEM) continue;

    r = fast_rand64_seq(round);
    if(arch_put_mem(state, op, r, pid) < 0) return -1;
    verbose(5, "\t\t%s = 0x%jx", op.to_str().c_str(), r);
  }

  return 0;
}


static int
rerandomize_memop_dependency(state_t *state, Operand &mem_op, gpreg_t dep, 
                             int pid, unsigned round, unsigned attempt)
{
  gpreg_t r;

  /* Don't fuzz the PC in PC-relative memory operands. */
  if(dep == PC_REG) return 0;
  /* Don't fuzz with the stack pointer. */
  if(dep == SP_REG) return 0;

  if(dep == mem_op.mem.segment.idx) {
    /* XXX: segments not currently handled, just set to zero.
     *      See also disasm.cc if you're adding segment support. */
    r = 0;
    verbose(3, "\t\tsegment = 0x%jx", r);
    arch_put_gpreg(state, dep, r, pid);
  } else if(dep == mem_op.mem.base.idx) {
    r = ((attempt ? fast_rand64() : fast_rand64_seq(round)) 
          % (MEMBASE_MAX-MEMBASE_MIN)) + MEMBASE_MIN;
    verbose(3, "\t\tbase = 0x%jx", r);
    arch_put_gpreg(state, dep, r, pid);
  } else if(dep == mem_op.mem.index.idx) {
    r = ((attempt ? fast_rand64() : fast_rand64_seq(round)) 
          % (MEMINDX_MAX-MEMINDX_MIN)) + MEMINDX_MIN;
    verbose(3, "\t\tindex = 0x%jx", r);
    arch_put_gpreg(state, dep, r, pid);
  } else {
    /* Unexpected type of dependency */
    return -1;
  }

  return 0;
}


static int
adjust_invalidated_memops(state_t *state, std::vector<Operand> &ops, 
                          int fuzz_op, int pid)
{
  Operand *src_op;
  memaddr_t memaddr;
  memval_t  memval;

  src_op = &ops[fuzz_op];
  if(src_op->fuzz_bit > 0) {
    for(auto dst_op: src_op->affects) {
      memaddr = dst_op->mem.addr;
      compute_mem_addr(*dst_op, state);
      if(memaddr != dst_op->mem.addr) {
        verbose(3, "Memory operand 0x%jx changed to 0x%jx, copying value",
                memaddr, dst_op->mem.addr);
        memval = arch_get_mem_val(state, memaddr);
        /* Need to read first to make sure all relevant addrs are mapped */
        if(arch_get_mem(state, ops, pid) < 0) return -1;
        if(arch_put_mem(state, *dst_op, memval, pid) < 0) return -1;
      }
    }
  }

  return 0;
}


static bool
valid_cflow_target(uint64_t target)
{
  return (target >= (uintptr_t)cflow_target_buf) 
         && (target < ((uintptr_t)cflow_target_buf + cflow_target_buf_sz));
}


static int
bound_cflow_targets(state_t *state, std::string &insn,  
                    std::vector<Operand> &ops, int pid)
{
  gpreg_t r, r_orig;
  memval_t m, m_orig;

  if(!insn_str2props[insn].is_cflow) return 0;

  for(auto &src_op: ops) {
    if(!(src_op.access & Operand::OP_AC_READ)) continue;
    if(src_op.is_gpreg()) {
      if(src_op.is_pc() || src_op.is_sp()) {
        continue;
      }
    }

    if((src_op.type == Operand::OP_TYPE_REG)
       && (src_op.reg.type == Operand::OP_REGTYPE_GP)
       && src_op.affects.empty()) {

      r  = arch_get_gpreg_val(state, src_op.reg.idx);
      r_orig = r;
      r %= (gpreg_t)cflow_target_buf_sz;
      r += (uintptr_t)cflow_target_buf;
  
      if(r != r_orig) {
        verbose(3, "\t\tAdjusting potential cflow target (reg): 0x%jx -> 0x%jx", 
                r_orig, r);
      }
  
      if(arch_put_gpreg(state, src_op.reg.idx, r, pid) < 0) return -1;

    } else if(src_op.type == Operand::OP_TYPE_MEM) {

      m = arch_get_mem_val(state, src_op.mem.addr);
      m_orig = m;
      m %= (memval_t)cflow_target_buf_sz;
      m += (uintptr_t)cflow_target_buf;

      if(m != m_orig) {
        verbose(3, "\t\tAdjusting potential cflow target (mem): 0x%jx -> 0x%jx",
                m_orig, m);
      }

      if(arch_put_mem(state, src_op, m, pid) < 0) return -1;

    } else if(src_op.type == Operand::OP_TYPE_TOS) {

      m = arch_get_tos_val(state);
      m_orig = m;
      m %= (memval_t)cflow_target_buf_sz;
      m += (uintptr_t)cflow_target_buf;

      if(m != m_orig) {
        verbose(3, "\t\tAdjusting potential cflow target (tos): 0x%jx -> 0x%jx",
                m_orig, m);
      }

      if(arch_put_tos(state, src_op.stack_offset, m, pid) < 0) return -1;

    }
  }

  return 0;
}


static int
generate_seed_state(state_t *state, std::string &insn, std::vector<Operand> &ops, 
                    int pid, unsigned round, bool track_implicit)
{
  unsigned i;
  const unsigned max_retries = 100;

  verbose(3, "Generating seed state...");

  /* Clear state and disassemble operands to find memory operand dependencies */
  verbose(3, "\tClearing register state");
  if(arch_get_regs(state, pid) < 0) return -1;
  if(arch_clear_regs(state, pid) < 0) return -1;
  if(disasm_operands_one(insn, ops, state, track_implicit) < 0) return -1;

  /* In round zero, use a clear seed state, in other rounds randomize state */
  if(round > 0) {
    verbose(3, "\tRandomizing registers");
    if(randomize_gpregs(insn, state, pid, round) < 0) return -1;
    if(randomize_spreg(insn, state, pid, round)  < 0) return -1;
    if(randomize_flags(state, pid, round) < 0) return -1;

    /* Recompute memory operands as they may depend on randomized state.
     * Adjust state as needed to ensure memory addrs fall within limits
     * set in arch.h. */
    for(auto &mem_op: ops) {
      if(mem_op.type != Operand::OP_TYPE_MEM) continue;

      i = 0;
      do {
        verbose(3, "\tRerandomizing memory operand dependencies");
        for(auto dep: mem_op.depends) {
          if(rerandomize_memop_dependency(state, mem_op, dep, pid, round, i) < 0) {
            return -1;
          }
        }
        compute_mem_addr(mem_op, state);
        verbose(3, "\t\taddr = 0x%jx (max = 0x%jx)", mem_op.mem.addr, MEMADDR_MAX);
        i++;
      } while(mem_op.mem.addr >= MEMADDR_MAX && i < max_retries);

      if(i >= max_retries) {
        verbose(3, "\tGiving up after %u attempts", max_retries);
        return -1;
      }
    }
  }

  /* Initialize memory state; clear memory in round zero, else randomize */
  if(arch_get_mem(state, ops, pid) < 0) return -1;
  for(auto &op: ops) {
    if(op.type != Operand::OP_TYPE_TOS) continue;
    if(arch_get_tos(state, op.stack_offset, pid) < 0) return -1;
  }
  if(round == 0) {
    verbose(3, "\tClearing memory state");
    if(arch_clear_mem(state, ops, pid) < 0) return -1;
    if(arch_clear_tos(state, ops, pid) < 0) return -1;
  } else {
    verbose(3, "\tRandomizing memory state");
    if(randomize_memops(state, ops, pid, round) < 0) return -1;
    if(randomize_tos   (state, ops, pid, round) < 0) return -1;
  }

  /* Adjust state as needed to ensure potential indirect control flow
   * targets fall within cflow_target_buf. */
  verbose(3, "\tBounding potential indirect control flow targets");
  bound_cflow_targets(state, insn, ops, pid);

  return 0;
}


static std::pair<int, int>
fuzz_src_ops(std::string &insn, std::vector<Operand> &ops, state_t *state, int pid)
{
  size_t i;
  int fuzz_op;
  Operand *op;
  SuperReg val;
  bool is_cflow;

  is_cflow = insn_str2props[insn].is_cflow;

  op      = NULL;
  fuzz_op = -1;
  for(i = 0; i < ops.size(); i++) {
    op = &ops[i];

    if(op->do_not_fuzz) {
      verbose(2, "Skipping fuzzing of operand '%s' (marked as do not fuzz)", 
              op->to_str().c_str());
      continue;
    }

    if(op->type == Operand::OP_TYPE_NONE) continue;
    if((op->type == Operand::OP_TYPE_REG) 
       && (op->reg.type == Operand::OP_REGTYPE_NONE)) continue;
    if(!(op->access & Operand::OP_AC_READ)) continue;
    if(op->is_gpreg()) {
      if(op->is_pc() || op->is_sp()) {
        verbose(2, "Skipping fuzzing of %s register", 
                gpreg_names[arch_gpreg_idx(op->reg.idx)]);
        continue;
      }
    }

    if(op->fuzz_bit == 8*op->size) continue; /* All bits already fuzzed */
    else if(op->fuzz_bit < 0) {
      /* This is the first iteration for this operand, so leave it unchanged
       * as a baseline case. */
      op->fuzz_bit = 0;
      if(verbosity >= 2) {
        verbose(2, "Fuzzing operand %zu (%s): 0x%jx", 
                i, op->to_str().c_str(), arch_get_val(state, *op).to_uint64());
      }
    } else {
      val = arch_get_val(state, *op);
      val.flip_bit(op->offset + op->fuzz_bit);

      if(is_cflow && !valid_cflow_target(val.to_uint64())) {
        if(verbosity >= 2) {
          verbose(2, "Fuzzing operand %zu (%s): 0x%jx (bit %u flipped); "
                     "potential cflow target 0x%jx would be out of bounds, skipping",
                  i, op->to_str().c_str(), val.to_uint64(), op->offset + op->fuzz_bit,
                  val.to_uint64());
        }
      } else if(op->is_gpreg(FLAGS_REG) 
                && !((uint64_t)FLAGS_MASK & ((uint64_t)1 << op->fuzz_bit))) {
        if(verbosity >= 2) {
          verbose(2, "Fuzzing operand %zu (%s): 0x%jx (bit %u flipped); "
                     "flags would be invalid, skipping",
                  i, op->to_str().c_str(), val.to_uint64(), op->offset + op->fuzz_bit);
        }
      } else {
        if(arch_put(state, *op, val, pid) < 0) {
          print_err("Cannot fuzz unwritable operand %zu (%s)", i, op->to_str().c_str());
          fuzz_op = -2;
          break;
        }
        if(verbosity >= 2) {
          verbose(2, "Fuzzing operand %zu (%s): 0x%jx (bit %u flipped)", 
                  i, op->to_str().c_str(), val.to_uint64(), op->offset + op->fuzz_bit);
          //if(op->type == Operand::OP_TYPE_MEM) dump_mem(state, pid, op->mem.addr-32, 64);
        }
      }

      op->fuzz_bit++;
    }

    fuzz_op = (int)i;
    break;
  }

  if(!op) {
    print_warn("No operand was fuzzed");
    return std::pair<int, int>(-1, -1);
  }

  /* fuzz_bit-1 is the just-fuzzed bit, if any */
  return std::pair<int, int>(fuzz_op, op->fuzz_bit-1); 
}


static void
set_trace(trace_t *trace, std::string &insn, std::vector<Operand> ops, 
          int fuzz_op, int fuzz_bit, state_t *state_pre, state_t *state_post)
{
  trace->fuzz_op  = fuzz_op;
  trace->fuzz_bit = fuzz_bit;
  trace->insn     = insn;
  trace->ops      = ops;
  copy_state(state_pre,  &trace->state_pre);
  copy_state(state_post, &trace->state_post);
}


static std::pair<insn_descriptor_t, std::string>
make_insn_descriptor(std::string &insn, std::vector<Operand> &ops)
{
  bool new_insn, implicit_ops;
  std::string mnem, op_str, op_descr, concrete_insn;
  std::pair<std::string, std::string> descr;
  static std::unordered_map<std::string, std::pair<std::string, std::string> > insn_cache;
  static std::set<std::string> name_cache;

  new_insn = false;
  if(insn_cache.count(insn) == 0) {
    std::tie(mnem, op_str) = disasm_one(insn);
    insn_cache[insn] = std::pair<std::string, std::string>(mnem, op_str);
    new_insn = true;
  } else {
    std::tie(mnem, op_str) = insn_cache[insn];
  }
  concrete_insn = mnem + "\t" + op_str;

  op_descr     = "";
  implicit_ops = false;
  for(auto &op: ops) {
    if(op.implicit) {
      if(!implicit_ops) {
        op_descr    += "(";
        implicit_ops = true;
      } else {
        op_descr += ",";
      }
    }

    if(op.implicit) op_descr += op.to_str() + ".";

    if     (op.type == Operand::OP_TYPE_REG) op_descr += "r";
    else if(op.type == Operand::OP_TYPE_IMM) op_descr += "i";
    else if(op.type == Operand::OP_TYPE_MEM) op_descr += "m";
    else if(op.type == Operand::OP_TYPE_TOS) op_descr += "s";
    else if(op.type == Operand::OP_TYPE_FP)  op_descr += "f";
    else                                     op_descr += "?";

    op_descr += std::to_string(op.size);

    if(op.access & Operand::OP_AC_READ) {
      op_descr += "R";
    }
    if(op.access & Operand::OP_AC_WRITE) {
      op_descr += "W";
    }
    if(op.predicate) {
      op_descr += "p";
    }
  }
  if(implicit_ops) op_descr += ")";

  descr = std::pair<std::string, std::string>(mnem, op_descr);
  if(new_insn) {
    insn_history[descr].push_back(concrete_insn);
    insn_descr2bytes[descr].push_back(insn);

    for(auto &op: ops) {
      insn_str2props[insn].op_summary.push_back(op_summary_t());

      insn_str2props[insn].op_summary.back().access    = op.access;
      insn_str2props[insn].op_summary.back().implicit  = op.implicit;
      insn_str2props[insn].op_summary.back().predicate = op.predicate;
      insn_str2props[insn].op_summary.back().flags     = op.flags;
      insn_str2props[insn].op_summary.back().size      = op.size;
      insn_str2props[insn].op_summary.back().name      = name_cache.insert(op.to_str()).first;
    }
    insn_descr2props[descr] = insn_str2props[insn];
  }

  return std::pair<insn_descriptor_t, std::string>(descr, concrete_insn);
}


static void
parse_insn_properties(std::string &insn)
{
  insn_props_t props;
  std::string mnem, op_str;

  std::tie(mnem, op_str) = disasm_one(insn, &props);
  insn_str2props[insn] = props;
}


static bit_observation_t
make_bit_observation(unsigned op_idx, unsigned bit_idx)
{
  return std::pair<unsigned, unsigned>(op_idx, bit_idx);
}


static gpreg_bit_t
make_gpreg_bit(Operand &op, unsigned bit)
{
  assert(op.is_gpreg());

  return std::pair<unsigned, unsigned>(op.reg.idx, bit);
}


static int
rollback_state_delta(state_t *state_pre, state_t *state_post, 
                     std::vector<Operand> &ops, int pid)
{
  size_t i, j;
  unsigned reg;

  for(i = 0; i < gpreg_count; i++) {
    reg = gpregs[i];
    j   = arch_gpreg_idx(reg);
    if(state_pre->gpregs[j] != state_post->gpregs[j]) {
      if(arch_put_gpreg(state_pre, reg, state_pre->gpregs[j], pid) < 0) {
        print_err("Failed to restore register %u to value 0x%jx for process %d",
                  reg, state_pre->gpregs[j], pid);
        return -1;
      }
    }
  }

  for(auto &kv: state_pre->mem) {
    if(kv.second != state_post->mem[kv.first]) {
      if(arch_put_mem(state_pre, kv.first, kv.second, pid) < 0) {
        print_err("Failed to restore memory address 0x%jx to value 0x%jx for process %d",
                  kv.first, kv.second, pid);
        return -1;
      }
    }
  }

  if(state_pre->tos != state_post->tos) {
    for(auto &op: ops) {
      if(op.type != Operand::OP_TYPE_TOS) continue;
      if(arch_put_tos(state_pre, op.stack_offset, state_pre->tos, pid) < 0) {
        print_err("Failed to restore top of stack (offset %hd) to value 0x%jx for process %d",
                  op.stack_offset, state_pre->tos, pid);
        return -1;
      }
    }
  }

  return 0;
}


static void
detect_lea_behavior(std::string &insn, std::vector<Operand> &ops, std::list<trace_t> &trace,
                    insn_descriptor_t &insn_descr, observation_t *obs)
{
  unsigned i, j, n, maybe_lea, lea_src, lea_dst, lea_len;
  memaddr_t addr;
  SuperReg dstval;

  n         = 0;
  maybe_lea = 0;
  lea_src   = 0;
  lea_dst   = 0;
  lea_len   = 0;

  for(std::list<trace_t>::iterator it = trace.begin(); it != trace.end(); it++) {
    i = it->fuzz_op;
    if(it->ops[i].type != Operand::OP_TYPE_MEM) continue;
    addr = it->ops[i].mem.addr;
    n++;

    for(j = 0; j < it->ops.size(); j++) {
      if(!it->ops[j].is_written()) continue;
      if(i == j) continue;

      dstval = arch_get_val(&it->state_post, it->ops[j]);
      if(dstval.to_uint64() == addr) {
        verbose(3, "Possible lea behavior: %s (0x%jx) -> %s (0x%jx)",
                it->ops[i].to_str().c_str(), addr,
                it->ops[j].to_str().c_str(), dstval.to_uint64());

        maybe_lea++;
        lea_src = i;
        lea_dst = j;
        lea_len = it->ops[j].size;
        break;
      }
    }
  }

  if((n > 0) && (maybe_lea == n)) {
    verbose(2, "Concluding lea behavior from this experiment (tentative)");
    obs->maybe_lea   = true;
    obs->copy_obs.src = lea_src;
    obs->copy_obs.dst = lea_dst;
    obs->copy_obs.len = lea_len;
  }
}


static void
detect_operand_propagation(std::string &insn, std::vector<Operand> &ops, std::list<trace_t> &trace,
                           insn_descriptor_t &insn_descr, observation_t *obs)
{
  int i;
  unsigned j, k, m, offset;
  SuperReg srcval, srcval_prev, dstval, dstval_prev;
  bit_observation_t src_obs, dst_obs;

  copy_state(&trace.begin()->state_pre, &obs->state_pre);
 
  /* XXX: Note that we start iterating at std::next(trace.begin()). This is 
   *      because in the first trace iteration, all source operands are known
   *      to be zero. It also means std::prev(it) below is always safe. */
  for(std::list<trace_t>::iterator it = std::next(trace.begin()); it != trace.end(); it++) {

    /* Get the source operand that was being fuzzed at this point in the trace */
    k = it->fuzz_op;
    srcval      = arch_get_val(&it->state_pre,            it->ops[k]);
    srcval_prev = arch_get_val(&std::prev(it)->state_pre, std::prev(it)->ops[k]);

    /* Find the most recently fuzzed bit in the source operand */
    i = it->fuzz_bit;
    if(i < 0) {
      /* This is a baseline case. Continue to next trace iteration. */
      continue;
    }

    offset = it->ops[k].offset;
    if(srcval.bit(offset + i) == srcval_prev.bit(offset + i)) {
      /* No bit was flipped, continue to next iteration. */
      continue;
    }

    verbose(3, "Checking effect of %s (0x%jx -> 0x%jx)", 
            it->ops[k].to_str().c_str(),
            srcval_prev.to_uint64(), srcval.to_uint64());

    src_obs = make_bit_observation(k, i);

    for(auto &op: it->ops) {
      obs->state_delta[src_obs].op2val[op.to_str()] = arch_get_val(&it->state_pre, op);
    }

    /* Find destination operand bits affected by flipping the source bit */
    for(m = 0; m < it->ops.size(); m++) {
      if(!(it->ops[m].access & Operand::OP_AC_WRITE)) continue;
      if(k == m) continue; /* Exclude effects of operands on themselves */

      dstval      = arch_get_val(&it->state_post,            it->ops[m]);
      dstval_prev = arch_get_val(&std::prev(it)->state_post, std::prev(it)->ops[m]);

      //verbose(3, "Saving concrete value for operand %u (%s)", m, dstval.to_str().c_str());
      obs->op_values[m].insert(dstval.to_str());

      verbose(2, "Detecting '%s' (0x%jx) effects on '%s' (0x%jx)", 
              it->ops[k].to_str().c_str(), srcval.to_uint64(), 
              it->ops[m].to_str().c_str(), dstval.to_uint64());

      if(dstval == dstval_prev) continue;
      else if(it->ops[m].is_pc() && 
              ((dstval.to_uint64() == dstval_prev.to_uint64())
               || (dstval.to_uint64() == dstval_prev.to_uint64()+insn.size())
               || (dstval.to_uint64()+insn.size() == dstval_prev.to_uint64()))) continue;

      verbose(2, "Destination value '%s': 0x%jx -> 0x%jx", 
              it->ops[m].to_str().c_str(), dstval_prev.to_uint64(), dstval.to_uint64());

      offset = it->ops[m].offset;
      for(j = 0; j < 8*it->ops[m].size; j++) {
        if(dstval.bit(offset + j) != dstval_prev.bit(offset + j)) {
          /* If the source bit is part of a predicate operand, then if it affects
           * the destination operand we assume it means that source bit is part of
           * the precondition for the instruction (it doesn't directly affect the
           * destination operand).
           *
           * In all other cases, we record the source bit as having a direct effect
           * on the destination operand. */
          if(it->ops[k].predicate) {
            predicates[insn_descr].insert(make_gpreg_bit(it->ops[k], i));
            verbose(2, "found predicate bit %u.%u", k, i);
          } else {
            dst_obs = make_bit_observation(m, j);
            obs->obs[src_obs].push_back(dst_obs);
            verbose(2, "%u.%u -> %u.%u", k, i, m, j);
          }
        }
      }
    }
  }
}


static void
detect_insn_effects(std::string &insn, std::vector<Operand> &ops, std::list<trace_t> &trace)
{
  insn_descriptor_t insn_descr;
  std::string concrete_insn;
  observation_t *obs;

  /* Ensure there's an entry even for instructions that yield no observations */
  std::tie(insn_descr, concrete_insn) = make_insn_descriptor(insn, ops);
  observations[insn_descr];

  verbose(2, "Checking effects of instruction '%s' (%s %s)", 
          replace_char(concrete_insn, '\t', ' ').c_str(), 
          insn_descr.first.c_str(), insn_descr.second.c_str());

  if(trace.size() < 2) return;

  observations[insn_descr].push_back(observation_t());
  obs = &observations[insn_descr].back();
  obs->concrete_insn = concrete_insn;

  detect_operand_propagation(insn, ops, trace, insn_descr, obs);
  if(obs->obs.empty()) {
    /* If we don't see any operand value propagation, check for lea-like behavior
     * where the memory operand's address is copied to the destination operand. */
    detect_lea_behavior(insn, ops, trace, insn_descr, obs);
  }
}


static int
analyze_insn(std::string &insn, int child, unsigned round, bool track_implicit)
{
  int fuzz_op, fuzz_bit;
  long long sp_delta;
  uintptr_t pc;
  std::vector<Operand> ops;
  std::list<trace_t> trace;
  state_t state_pre, state_post;

  /* Get the child's initial pc to restore later */
  pc = ptrace_get_pc(child);

  disasm_update_pc(pc, insn);

  /* Prepare instruction to fuzz */
  arch_put_insn(&state_pre, insn, pc, child);

  /* Generate pseudorandom child state before running instruction */
  if(generate_seed_state(&state_pre, insn, ops, child, round, track_implicit) < 0) {
    return -1;
  }

  while(1) {
    /* Fuzz the instruction's src operands; stop if nothing left to fuzz */
    std::tie(fuzz_op, fuzz_bit) = fuzz_src_ops(insn, ops, &state_pre, child);
    if(fuzz_op < 0) break;

    /* Recompute any memory addresses that may have changed due to fuzzing */
    if(adjust_invalidated_memops(&state_pre, ops, fuzz_op, child) < 0) return -1;

    /* Run the instruction in the child */
    verbose(2, "Stepping insn '%s' @ %p", bin2hex(insn).c_str(), pc);
    //dump_mem(&state_pre, child, 0x4000fc-32, 64);
    ptrace_step_insn(child);

    /* Get child state after running instruction and log insn observations */
    if(arch_get_regs(&state_post, child)      < 0) goto rollback;
    if(arch_get_mem (&state_post, ops, child) < 0) goto rollback;
    /* XXX: Note that the stack pointer may have changed by now, so we may be
     *      reading from a different address than we initialized and fuzzed.
     *      The delta is detected by the stack analyzer during disassembly, but
     *      not explicitly handled here. */
    for(auto &op: ops) {
      if(op.type != Operand::OP_TYPE_TOS) continue;
      /* The operand stack offset is the offset to the memory address touched
       * by the operand relative to the stack pointer BEFORE the instruction is
       * executed. Thus, sp_delta should translate the stack pointer back from 
       * its post-value to its pre-value, so that the offset applies correctly. */
      sp_delta = (long long)arch_get_gpreg_val(&state_pre, SP_REG) - (long long)arch_get_gpreg_val(&state_post, SP_REG);
      verbose(4, "\tAdjusting stack offset: stack pointer delta (pre-post): %lld, offset: %hd, effective offset: %hd", 
              sp_delta, op.stack_offset, op.stack_offset+sp_delta);
      if(arch_get_tos(&state_post, op.stack_offset+sp_delta, child) < 0) goto rollback;
    }

    trace.push_back(trace_t());
    set_trace(&trace.back(), insn, ops, fuzz_op, fuzz_bit, &state_pre, &state_post);

    /* Restore child's initial pc */
    ptrace_set_pc(child, pc);

    /* Roll back any register/memory changes made by the instruction */
    if(rollback_state_delta(&state_pre, &state_post, ops, child) < 0) return -1;
  }

  detect_insn_effects(insn, ops, trace);

  return 0;

rollback:
  rollback_state_delta(&state_pre, &state_post, ops, child);

  return -1;
}


static void
print_state(FILE *f, const std::string &prefix, state_t *state)
{
  size_t i;

  fprintf(f, "%sstate: ", prefix.c_str());

  for(i = 0; i < gpreg_count; i++) {
    fprintf(f, "%s(", gpreg_names[i]);
    fprintf(f, "%llx) ", state->gpregs[arch_gpreg_idx(gpregs[i])]);
  }

  for(auto &kv: state->mem) {
    fprintf(f, "%jx(%jx) ", kv.first, kv.second);
  }

  fprintf(f, "\n");
}


static void
print_state_delta(FILE *f, const std::string &prefix, state_delta_t *state_delta)
{
  fprintf(f, "%sdelta: ", prefix.c_str());

  for(auto &kv: state_delta->op2val) {
    fprintf(f, "%s(%016jx) ", kv.first.c_str(), kv.second.to_uint64());
  }

  fprintf(f, "\n");
}


static int
log_observations(std::string &log)
{
  FILE *f;

  if(log == "") {
    return 0;
  }

  f = fopen(log.c_str(), "w");
  if(!f) {
    print_err("Failed to open log file '%s'\n", log.c_str());
    return -1;
  }

  for(auto &kv: observations) {
    fprintf(f, "\n%s %s [", kv.first.first.c_str(), kv.first.second.c_str());
    for(auto &insn_str: insn_history[kv.first]) {
      fprintf(f, " %s; ", insn_str.c_str());
    }
    fprintf(f, "]\n");

    if(kv.second.empty()) fprintf(f, "\t-nil- (no mutable src operands)\n");
    for(auto &obs: kv.second) {
      print_state(f, "\t", &obs.state_pre);
      if(obs.obs.empty()) fprintf(f, "\t\t-nil-\n");
      for(auto &dep: obs.obs) {
        print_state_delta(f, "\t\t\t", &obs.state_delta[dep.first]);
        for(auto &dst_bit: dep.second) {
          fprintf(f, "\t\t\t%u.%u -> %u.%u\n", 
                  dep.first.first, dep.first.second,
                  dst_bit.first, dst_bit.second);
        }
      }
    }
  }

  fclose(f);

  return 0;
}


static int
detect_duplicate_insn_sigs()
{
  int ret;
  std::string sig, short_sig;
  std::map<std::string, std::list<std::string> > short_sig2sigs;
  std::map<std::string, insn_descriptor_t> sig2descr;
  std::list<std::string>::iterator insn_bytes, concrete_insn;

  ret = 0;

  for(auto &kv: insn_descr2props) {
    sig = kv.first.first + ' ' + kv.first.second;
    sig2descr[sig] = kv.first;
    short_sig = split(sig, '(')[0];
    short_sig2sigs[short_sig].push_back(sig);
  }

  for(auto &kv: short_sig2sigs) {
    if(kv.second.size() > 1) {
      print_err("Found conflicting signatures for '%s'", kv.first.c_str());
      for(auto &s: kv.second) {
        print_err("\t%s", s.c_str());
        insn_bytes    = insn_descr2bytes[sig2descr[s]].begin();
        concrete_insn = insn_history[sig2descr[s]].begin();
        while(insn_bytes != insn_descr2bytes[sig2descr[s]].end() 
              && concrete_insn != insn_history[sig2descr[s]].end()) {
          print_err("\t\t%s\t%s", bin2hex(*insn_bytes).c_str(), concrete_insn->c_str());
          insn_bytes++;
          concrete_insn++;
        }
      }

      ret = -1;
    }
  }

  return ret;
}

/******************************************************************************
 *                                   Main                                     *
 ******************************************************************************/

#define DEFAULT_SEEDS    100
#define DEFAULT_OBSFILE  ""
#define DEFAULT_RULEFILE "smudge.rules"

static void
print_usage(char *argv[], char *optstr)
{
  printf("Usage: %s [%s]\n", argv[0], optstr);
  printf("  -s <int>\tNumber of random seeds for fuzzing (default %u)\n", DEFAULT_SEEDS);
  printf("  -o <file>\tFilename for observations file (default '%s')\n", DEFAULT_OBSFILE);
  printf("  -r <file>\tFilename for rule file (default '%s')\n", DEFAULT_RULEFILE);
  printf("  -g <granularity>\tRule granularity (b = bit, B = byte, default B)\n");
  printf("  -i\tDisable tracking implicit operands\n");
  printf("  -v\tIncrease verbosity\n");
  printf("  -w\tDisable warnings\n");
  printf("  -h\tPrint this usage message\n");
}


static void
register_sighandlers()
{
  struct sigaction sigact;

  sigact.sa_handler = catch_sigint;
  sigemptyset(&sigact.sa_mask);
  sigact.sa_flags = 0;

  sigaction(SIGINT, &sigact, NULL);
}


int
main(int argc, char *argv[])
{
  FILE *f;
  int ret, opt;
  unsigned i, seeds;
  mode_t old_umask;
  bool track_implicit;
  pid_t child;
  char *buf, granularity;
  size_t len;
  std::string s, fifo_name, cmd, log, rulefile, mnem, op_str;
  char optstr[] = "s:o:r:g:ivwh";
  std::list<std::string> insns;

  register_sighandlers();

  child          = 0;
  ret            = 0;
  f              = NULL;
  buf            = NULL;
  granularity    = 'B';
  len            = 0;
  seeds          = DEFAULT_SEEDS;
  log            = DEFAULT_OBSFILE;
  rulefile       = DEFAULT_RULEFILE;
  track_implicit = true;

  opterr = 0;
  while((opt = getopt(argc, argv, optstr)) != -1) {
    switch(opt) {
    case 's':
      seeds = strtoul(optarg, NULL, 0);
      break;
    case 'o':
      log = std::string(optarg);
      break;
    case 'r':
      rulefile = std::string(optarg);
      break;
    case 'g':
      granularity = optarg[0];
      break;
    case 'i':
      track_implicit = false;
      break;
    case 'v':
      verbosity++;
      break;
    case 'w':
      warnings = 0;
      break;
    case 'h':
    default:
      print_usage(argv, optstr);
      return 1;
    }
  }

  if(geteuid() != 0) {
    print_warn("You are running as a non-root user. "
               "This may prevent %s from fuzzing certain instructions.", argv[0]);
  }

  if(seeds < 1) {
    printf("-s must be at least 1\n");
    print_usage(argv, optstr);
    return 1;
  }
  if(granularity != 'b' && granularity != 'B') {
    printf("-g must be 'b' or 'B'\n");
    print_usage(argv, optstr);
    return 1;
  }

  child = ptrace_init();
  if(child < 0) goto error;
  if(!child)    goto done;

  if(arch_init(child) < 0) {
    print_err("Failed to initialize arch config");
    goto error;
  }

  old_umask = umask(0);
  fifo_name = SMUDGE_FIFO_NAME + std::to_string(getpid());
  if(mkfifo(fifo_name.c_str(), 0666) < 0) {
    perror("Failed to create fifo");
    goto error;
  }
  umask(old_umask);

  f = fopen(fifo_name.c_str(), "rw");
  if(!f) {
    perror("Failed to open fifo");
    goto error;
  }

  /* Buffer instructions received on the fifo */
  while(getline(&buf, &len, f) != -1) {
    s = std::string(buf);
    s = hex2bin(trim(s));
    insns.push_back(std::string(s));
  }

  if(disasm_init(insns) < 0) goto error;

  /* Analyze buffered instructions */
  for(auto &insn: insns) {
    if(force_halt) break;

    parse_insn_properties(insn);
    if(verbosity >= 1) {
      std::tie(mnem, op_str) = disasm_one(insn);
      mnem = mnem + " " + op_str;
      verbose(1, "Analyzing insn '%s' (%s)", mnem.c_str(), bin2hex(insn).c_str());
    }
    for(i = 0; i < seeds; i++) {
      if(analyze_insn(insn, child, i, track_implicit) < 0) {
        print_err("Failed to analyze instruction '%s' (round %u)", 
                  bin2hex(insn).c_str(), i);
      }
    }
  }

  if(verbosity > 1) {
    verbose(2, "\nFinal memory map of process %d", child);
    verbose(2, "--------------------------------");
    fflush(stdout);
    fflush(stderr);
    cmd = "cat /proc/" + std::to_string(child) + "/maps";
    if(system(cmd.c_str()) < 0) {
      verbose(2, "%s failed", cmd.c_str());
    }
  }

  if(log_observations(log) < 0) goto error;

  if(detect_duplicate_insn_sigs() < 0) {
    //goto error;
  }

  ptrace_fini(child);
  child = 0;

  if(deduce_taint_rules(observations, insn_history, insn_descr2props, predicates,
                        seeds, granularity, rulefile) < 0) goto error;

  goto done;

error:
  ret = -1;

done:
  ptrace_fini(child);
  disasm_fini();

  if(f) {
    fclose(f);
    unlink(fifo_name.c_str());
  }
  if(buf) free(buf);

  return ret;
}

