#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>

#include <list>
#include <string>
#include <vector>
#include <utility>
#include <algorithm>
#include <map>

#include <capstone/capstone.h>
#include <keystone/keystone.h>

#include <sys/reg.h>

#include "log.h"
#include "arch.h"
#include "xstring.h"
#include "stack_analyzer.h"
#include "disasm.h"

static csh dis;
static ks_engine *ks;
static bool capstone_inited = false;
static bool keystone_inited = false;

static uintptr_t disasm_pc      = 0;
static uintptr_t disasm_next_pc = 0;

typedef struct implicit_operand {
  implicit_operand() : reg(0), rw(0) {}
  implicit_operand(uint16_t _reg, uint8_t _rw) : reg(_reg), rw(_rw) {}

  uint16_t reg;
  uint8_t  rw;
} implicit_operand_t;

static Operand *find_reg_operand      (std::vector<Operand> &ops, op_reg r);
static Operand *find_mem_dependency   (std::vector<Operand> &ops, op_reg r);
static bool     is_cs_cflow_ins       (cs_insn *insn);
static int      get_implicit_operands (cs_insn *insn, std::vector<implicit_operand_t> &implicits);


/******************************************************************************
 *                    Architecture-dependent functions                        *
 ******************************************************************************/

#if defined(__x86__) /* x86 and x86-64 */
static uint8_t
cs_to_smudge_type_x86(x86_op_type op)
{
  switch(op) {
  case X86_OP_REG:
    return Operand::OP_TYPE_REG;
  case X86_OP_IMM:
    return Operand::OP_TYPE_IMM;
  case X86_OP_MEM:
    return Operand::OP_TYPE_MEM;
#if CS_API_MAJOR < 4 /* X86_OP_FP does not exist in later versions */
  case X86_OP_FP:
    return Operand::OP_TYPE_FP;
#endif
  case X86_OP_INVALID:
  default:
    return Operand::OP_TYPE_NONE;
  }
}


static op_reg
cs_to_smudge_reg_x86(x86_reg cs_reg)
{
  op_reg reg = { 0, Operand::OP_REGTYPE_NONE };

  switch(cs_reg) {

  /* General purpose registers */
  case X86_REG_AH:
  case X86_REG_AL:
  case X86_REG_AX:
  case X86_REG_EAX:
  case X86_REG_RAX:
#if defined (__x86_64__)
    reg = { RAX, Operand::OP_REGTYPE_GP };
#else
    reg = { EAX, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_BH:
  case X86_REG_BL:
  case X86_REG_BX:
  case X86_REG_EBX:
  case X86_REG_RBX:
#if defined (__x86_64__)
    reg = { RBX, Operand::OP_REGTYPE_GP };
#else
    reg = { EBX, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_CH:
  case X86_REG_CL:
  case X86_REG_CX:
  case X86_REG_ECX:
  case X86_REG_RCX:
#if defined (__x86_64__)
    reg = { RCX, Operand::OP_REGTYPE_GP };
#else
    reg = { ECX, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_DH:
  case X86_REG_DL:
  case X86_REG_DX:
  case X86_REG_EDX:
  case X86_REG_RDX:
#if defined (__x86_64__)
    reg = { RDX, Operand::OP_REGTYPE_GP };
#else
    reg = { EDX, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_SPL:
  case X86_REG_SP:
  case X86_REG_ESP:
  case X86_REG_RSP:
#if defined (__x86_64__)
    reg = { RSP, Operand::OP_REGTYPE_GP };
#else
    reg = { ESP, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_BPL:
  case X86_REG_BP:
  case X86_REG_EBP:
  case X86_REG_RBP:
#if defined (__x86_64__)
    reg = { RBP, Operand::OP_REGTYPE_GP };
#else
    reg = { EBP, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_SIL:
  case X86_REG_SI:
  case X86_REG_ESI:
  case X86_REG_RSI:
#if defined (__x86_64__)
    reg = { RSI, Operand::OP_REGTYPE_GP };
#else
    reg = { ESI, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_DIL:
  case X86_REG_DI:
  case X86_REG_EDI:
  case X86_REG_RDI:
#if defined (__x86_64__)
    reg = { RDI, Operand::OP_REGTYPE_GP };
#else
    reg = { EDI, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_R8B:
  case X86_REG_R8W:
  case X86_REG_R8D:
  case X86_REG_R8:
#if defined (__x86_64__)
    reg = { R8, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_R9B:
  case X86_REG_R9W:
  case X86_REG_R9D:
  case X86_REG_R9:
#if defined (__x86_64__)
    reg = { R9, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_R10B:
  case X86_REG_R10W:
  case X86_REG_R10D:
  case X86_REG_R10:
#if defined (__x86_64__)
    reg = { R10, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_R11B:
  case X86_REG_R11W:
  case X86_REG_R11D:
  case X86_REG_R11:
#if defined (__x86_64__)
    reg = { R11, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_R12B:
  case X86_REG_R12W:
  case X86_REG_R12D:
  case X86_REG_R12:
#if defined (__x86_64__)
    reg = { R12, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_R13B:
  case X86_REG_R13W:
  case X86_REG_R13D:
  case X86_REG_R13:
#if defined (__x86_64__)
    reg = { R13, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_R14B:
  case X86_REG_R14W:
  case X86_REG_R14D:
  case X86_REG_R14:
#if defined (__x86_64__)
    reg = { R14, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_R15B:
  case X86_REG_R15W:
  case X86_REG_R15D:
  case X86_REG_R15:
#if defined (__x86_64__)
    reg = { R15, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_CS:
    reg = { CS, Operand::OP_REGTYPE_GP };
    break;

  case X86_REG_DS:
    reg = { DS, Operand::OP_REGTYPE_GP };
    break;

  case X86_REG_ES:
    reg = { ES, Operand::OP_REGTYPE_GP };
    break;

  case X86_REG_FS:
    reg = { FS, Operand::OP_REGTYPE_GP };
    break;

  case X86_REG_GS:
    reg = { GS, Operand::OP_REGTYPE_GP };
    break;

  case X86_REG_SS:
    reg = { SS, Operand::OP_REGTYPE_GP };
    break;

  case X86_REG_IP:
  case X86_REG_EIP:
  case X86_REG_RIP:
#if defined (__x86_64__)
    reg = { RIP, Operand::OP_REGTYPE_GP };
#else
    reg = { EIP, Operand::OP_REGTYPE_GP };
#endif
    break;

  case X86_REG_EFLAGS:
    reg = { EFLAGS, Operand::OP_REGTYPE_GP };
    break;

  /* Floating point registers */
  case X86_REG_ST0:
  case X86_REG_FP0:
    reg = { ST0, Operand::OP_REGTYPE_FP };
    break;

  case X86_REG_ST1:
  case X86_REG_FP1:
    reg = { ST1, Operand::OP_REGTYPE_FP };
    break;

  case X86_REG_ST2:
  case X86_REG_FP2:
    reg = { ST2, Operand::OP_REGTYPE_FP };
    break;

  case X86_REG_ST3:
  case X86_REG_FP3:
    reg = { ST3, Operand::OP_REGTYPE_FP };
    break;

  case X86_REG_ST4:
  case X86_REG_FP4:
    reg = { ST4, Operand::OP_REGTYPE_FP };
    break;

  case X86_REG_ST5:
  case X86_REG_FP5:
    reg = { ST5, Operand::OP_REGTYPE_FP };
    break;

  case X86_REG_ST6:
  case X86_REG_FP6:
    reg = { ST6, Operand::OP_REGTYPE_FP };
    break;

  case X86_REG_ST7:
  case X86_REG_FP7:
    reg = { ST7, Operand::OP_REGTYPE_FP };
    break;

  /* SIMD registers */
  case X86_REG_XMM0:
  case X86_REG_YMM0:
  case X86_REG_ZMM0:
    reg = { XMM0, Operand::OP_REGTYPE_SIMD };
    break;

  case X86_REG_XMM1:
  case X86_REG_YMM1:
  case X86_REG_ZMM1:
    reg = { XMM1, Operand::OP_REGTYPE_SIMD };
    break;

  case X86_REG_XMM2:
  case X86_REG_YMM2:
  case X86_REG_ZMM2:
    reg = { XMM2, Operand::OP_REGTYPE_SIMD };
    break;

  case X86_REG_XMM3:
  case X86_REG_YMM3:
  case X86_REG_ZMM3:
    reg = { XMM3, Operand::OP_REGTYPE_SIMD };
    break;

  case X86_REG_XMM4:
  case X86_REG_YMM4:
  case X86_REG_ZMM4:
    reg = { XMM4, Operand::OP_REGTYPE_SIMD };
    break;

  case X86_REG_XMM5:
  case X86_REG_YMM5:
  case X86_REG_ZMM5:
    reg = { XMM5, Operand::OP_REGTYPE_SIMD };
    break;

  case X86_REG_XMM6:
  case X86_REG_YMM6:
  case X86_REG_ZMM6:
    reg = { XMM6, Operand::OP_REGTYPE_SIMD };
    break;

  case X86_REG_XMM7:
  case X86_REG_YMM7:
  case X86_REG_ZMM7:
    reg = { XMM7, Operand::OP_REGTYPE_SIMD };
    break;

  case X86_REG_XMM8:
  case X86_REG_YMM8:
  case X86_REG_ZMM8:
#if defined(__x86_64__)
    reg = { XMM8, Operand::OP_REGTYPE_SIMD };
#endif
    break;

  case X86_REG_XMM9:
  case X86_REG_YMM9:
  case X86_REG_ZMM9:
#if defined(__x86_64__)
    reg = { XMM9, Operand::OP_REGTYPE_SIMD };
#endif
    break;

  case X86_REG_XMM10:
  case X86_REG_YMM10:
  case X86_REG_ZMM10:
#if defined(__x86_64__)
    reg = { XMM10, Operand::OP_REGTYPE_SIMD };
#endif
    break;

  case X86_REG_XMM11:
  case X86_REG_YMM11:
  case X86_REG_ZMM11:
#if defined(__x86_64__)
    reg = { XMM11, Operand::OP_REGTYPE_SIMD };
#endif
    break;

  case X86_REG_XMM12:
  case X86_REG_YMM12:
  case X86_REG_ZMM12:
#if defined(__x86_64__)
    reg = { XMM12, Operand::OP_REGTYPE_SIMD };
#endif
    break;

  case X86_REG_XMM13:
  case X86_REG_YMM13:
  case X86_REG_ZMM13:
#if defined(__x86_64__)
    reg = { XMM13, Operand::OP_REGTYPE_SIMD };
#endif
    break;

  case X86_REG_XMM14:
  case X86_REG_YMM14:
  case X86_REG_ZMM14:
#if defined(__x86_64__)
    reg = { XMM14, Operand::OP_REGTYPE_SIMD };
#endif
    break;

  case X86_REG_XMM15:
  case X86_REG_YMM15:
  case X86_REG_ZMM15:
#if defined(__x86_64__)
    reg = { XMM15, Operand::OP_REGTYPE_SIMD };
#endif
    break;

  /* Unsupported registers */
  case X86_REG_EIZ:
  case X86_REG_RIZ:
  case X86_REG_FPSW:
  case X86_REG_CR0:
  case X86_REG_CR1:
  case X86_REG_CR2:
  case X86_REG_CR3:
  case X86_REG_CR4:
  case X86_REG_CR5:
  case X86_REG_CR6:
  case X86_REG_CR7:
  case X86_REG_CR8:
  case X86_REG_CR9:
  case X86_REG_CR10:
  case X86_REG_CR11:
  case X86_REG_CR12:
  case X86_REG_CR13:
  case X86_REG_CR14:
  case X86_REG_CR15:
  case X86_REG_DR0:
  case X86_REG_DR1:
  case X86_REG_DR2:
  case X86_REG_DR3:
  case X86_REG_DR4:
  case X86_REG_DR5:
  case X86_REG_DR6:
  case X86_REG_DR7:
  case X86_REG_DR8:
  case X86_REG_DR9:
  case X86_REG_DR10:
  case X86_REG_DR11:
  case X86_REG_DR12:
  case X86_REG_DR13:
  case X86_REG_DR14:
  case X86_REG_DR15:
  case X86_REG_K0:
  case X86_REG_K1:
  case X86_REG_K2:
  case X86_REG_K3:
  case X86_REG_K4:
  case X86_REG_K5:
  case X86_REG_K6:
  case X86_REG_K7:
  case X86_REG_MM0:
  case X86_REG_MM1:
  case X86_REG_MM2:
  case X86_REG_MM3:
  case X86_REG_MM4:
  case X86_REG_MM5:
  case X86_REG_MM6:
  case X86_REG_MM7: 
  case X86_REG_XMM16:
  case X86_REG_XMM17:
  case X86_REG_XMM18:
  case X86_REG_XMM19:
  case X86_REG_XMM20:
  case X86_REG_XMM21:
  case X86_REG_XMM22:
  case X86_REG_XMM23:
  case X86_REG_XMM24:
  case X86_REG_XMM25:
  case X86_REG_XMM26:
  case X86_REG_XMM27:
  case X86_REG_XMM28:
  case X86_REG_XMM29:
  case X86_REG_XMM30:
  case X86_REG_XMM31:
  case X86_REG_YMM16:
  case X86_REG_YMM17:
  case X86_REG_YMM18:
  case X86_REG_YMM19:
  case X86_REG_YMM20:
  case X86_REG_YMM21:
  case X86_REG_YMM22:
  case X86_REG_YMM23:
  case X86_REG_YMM24:
  case X86_REG_YMM25:
  case X86_REG_YMM26:
  case X86_REG_YMM27:
  case X86_REG_YMM28:
  case X86_REG_YMM29:
  case X86_REG_YMM30:
  case X86_REG_YMM31:
  case X86_REG_ZMM16:
  case X86_REG_ZMM17:
  case X86_REG_ZMM18:
  case X86_REG_ZMM19:
  case X86_REG_ZMM20:
  case X86_REG_ZMM21:
  case X86_REG_ZMM22:
  case X86_REG_ZMM23:
  case X86_REG_ZMM24:
  case X86_REG_ZMM25:
  case X86_REG_ZMM26:
  case X86_REG_ZMM27:
  case X86_REG_ZMM28:
  case X86_REG_ZMM29:
  case X86_REG_ZMM30:
  case X86_REG_ZMM31: 
  default:
    break;
  }

  return reg;
}


static void
set_reg_op_x86(Operand *op, x86_reg r)
{
  op->reg = cs_to_smudge_reg_x86(r);
  if(op->reg.type == Operand::OP_REGTYPE_NONE) op->type = Operand::OP_TYPE_NONE;

  if((r == X86_REG_AH) || (r == X86_REG_BH)
     || (r == X86_REG_CH) || (r == X86_REG_DH)) {
    op->offset = 8;
  }
}


static void
apply_capstone_workarounds_x86(cs_insn *insn, std::vector<Operand> &ops)
{
  /* Fix incorrect operand access modes.
   * See also https://github.com/aquynh/capstone/issues/1440 
   */
  if(!strncmp("call", insn->mnemonic, strlen("call"))) {
    ops[0].access = Operand::OP_AC_READ;
  } else if(!strncmp("cmov", insn->mnemonic, strlen("cmov"))) {
    ops[0].access = Operand::OP_AC_WRITE;
  } else if(!strncmp("movzx", insn->mnemonic, strlen("movzx"))) {
    ops[0].access = Operand::OP_AC_WRITE;
  }
}


static int
disasm_operands_x86(cs_insn *insn, std::vector<Operand> &ops, state_t *state, 
                    bool track_implicit)
{
  int stack_offset;
  short stack_rw;
  size_t i, guessed_stack_access_sz;
  bool do_not_fuzz;
  cs_x86_op *cs_op;
  x86_reg reg;
  Operand *op;
  op_reg segment, base, index;
  std::string insn_bytes;
  std::vector<implicit_operand_t> implicits;

  guessed_stack_access_sz = 0;
  for(i = 0; i < insn->detail->x86.op_count; i++) {
    cs_op = &insn->detail->x86.operands[i];
    ops.push_back(Operand());
    op = &ops.back();

    if(cs_op->access & CS_AC_READ)  op->access |= Operand::OP_AC_READ;
    if(cs_op->access & CS_AC_WRITE) op->access |= Operand::OP_AC_WRITE;
    op->implicit = false;
    op->index = (int)i;
    op->type  = cs_to_smudge_type_x86(cs_op->type);
    op->size  = cs_op->size;
    if(op->size > guessed_stack_access_sz) {
      /* Guess that the stack is accessed at same granularity as explicit ops */
      guessed_stack_access_sz = op->size;
    }

    if(op->type == Operand::OP_TYPE_IMM) {
      op->imm = cs_op->imm;

    } else if(op->type == Operand::OP_TYPE_REG) {
      set_reg_op_x86(op, cs_op->reg);

    } else if(op->type == Operand::OP_TYPE_FP) {
#if CS_API_MAJOR < 4 /* cs_op->fp does not exist in later versions */
      op->fp = cs_op->fp;
#else
      op->fp = 0;
#endif

    } else if(op->type == Operand::OP_TYPE_MEM) {
      segment = { 0, Operand::OP_REGTYPE_NONE };
      base    = { 0, Operand::OP_REGTYPE_NONE };
      index   = { 0, Operand::OP_REGTYPE_NONE };

      if(cs_op->mem.segment != X86_REG_INVALID) segment = cs_to_smudge_reg_x86(cs_op->mem.segment);
      if(cs_op->mem.base    != X86_REG_INVALID) base    = cs_to_smudge_reg_x86(cs_op->mem.base);
      if(cs_op->mem.index   != X86_REG_INVALID) index   = cs_to_smudge_reg_x86(cs_op->mem.index);

      if((cs_op->mem.segment  != X86_REG_INVALID && segment.type == Operand::OP_REGTYPE_NONE)
         || (cs_op->mem.base  != X86_REG_INVALID && base.type    == Operand::OP_REGTYPE_NONE)
         || (cs_op->mem.index != X86_REG_INVALID && index.type   == Operand::OP_REGTYPE_NONE)) {
        print_err("Failed to parse memory operand");
        op->type = Operand::OP_TYPE_NONE;
        return -1;
      } else {
        op->mem.segment = segment;
        op->mem.base    = base;
        op->mem.index   = index;
        op->mem.scale   = cs_op->mem.scale;
        op->mem.disp    = cs_op->mem.disp;

        compute_mem_addr(*op, state);
      }
    }
  }

  if(!track_implicit) return 0;

  if(get_implicit_operands(insn, implicits) < 0) {
    print_err("Failed to get implicit operands");
    return -1;
  }

  for(i = 0; i < implicits.size(); i++) {
    reg  = (x86_reg)implicits[i].reg;
    base = cs_to_smudge_reg_x86(reg);

    /* Fuzzing segment/base/index registers for memory operands will mess things up. */
    do_not_fuzz = false;
    if(find_mem_dependency(ops, base)) do_not_fuzz = true;

    ops.push_back(Operand());
    op = &ops.back();

    set_reg_op_x86(op, reg);
    op->implicit    = true;
    op->index       = -1;
    op->type        = Operand::OP_TYPE_REG;
    op->size        = sizeof(gpreg_t); // FIXME: this may not be correct in all cases
    op->access      = implicits[i].rw;
    op->do_not_fuzz = do_not_fuzz;

    if(op->reg.idx == FLAGS_REG) op->flags = true;
  }

  /* Mark predicate operands. For x86 the only possible predicate registers are
   * eflags (e.g. for cmov/fcmov) and rcx (e.g. for rep). If these are read
   * implicitly we assume they're used as predicates. For other architectures,
   * such as ARM, a different heuristic may be needed, e.g. a third gpreg
   * operand is a predicate. */
  for(i = 0; i < ops.size(); i++) {
    op = &ops[i];
    if(op->implicit && op->is_gpreg() && op->is_read() && predicate_gpregs.count(op->reg.idx)) {
      op->predicate = true;
    }
  }

  /* For instructions that implicitly reference the stack pointer, add the top of stack
   * as an implicit operand that we'll fuzz and check for changes. This is needed
   * to detect proper taint propagation behavior for push/pop instructions. */
  for(i = 0; i < ops.size(); i++) {
    if(ops[i].is_gpreg() && ops[i].reg.idx == SP_REG && ops[i].implicit) {
      ops.push_back(Operand());
      op = &ops.back();

      if(guessed_stack_access_sz == 0) guessed_stack_access_sz = sizeof(memval_t);

      op->type     = Operand::OP_TYPE_TOS;
      op->implicit = true;
      op->size     = guessed_stack_access_sz;

      insn_bytes   = std::string((const char*)insn->bytes, insn->size);
      stack_offset = 0;
      stack_rw     = 0x11;
      if(detect_stack_access_offset(insn_bytes, guessed_stack_access_sz, &stack_offset, &stack_rw) < 0) {
        print_warn("Stack analysis failed, assuming offset 0 read/write");
      }

      verbose(4, "\t\tStack analysis for opcode '%s': [stack%+d].%s%s",
              bin2hex(insn_bytes).c_str(), stack_offset, 
              (stack_rw & 0x10) ? "R" : "", (stack_rw & 0x01) ? "W" : "");

      op->stack_offset = (int8_t)stack_offset;
      op->access = 0;
      if(stack_rw & 0x10) op->access |= Operand::OP_AC_READ;
      if(stack_rw & 0x01) op->access |= Operand::OP_AC_WRITE;

      break;
    }
  }

  return 0;
}

#else
  #error "Unsupported architecture"

#endif


/******************************************************************************
 *                     Architecture-neutral functions                         *
 ******************************************************************************/

static int
get_implicit_operands(cs_insn *insn, std::vector<implicit_operand_t> &implicits)
{
  /*
   * Implicit operand detection only works in recent Capstone versions that 
   * have the cs_regs_access() API.
   */

#if CS_API_MAJOR >= 4
  unsigned i;
  uint16_t reg;
  std::map<uint16_t, implicit_operand_t> implicits_lookup;

  for(i = 0; i < insn->detail->regs_read_count; i++) {
    reg = insn->detail->regs_read[i];
    implicits_lookup[reg] = implicit_operand_t(reg, Operand::OP_AC_READ);
  }
  for(i = 0; i < insn->detail->regs_write_count; i++) {
    reg = insn->detail->regs_write[i];
    if(implicits_lookup.find(reg) != implicits_lookup.end()) {
      implicits_lookup[reg].rw |= Operand::OP_AC_WRITE;
    } else {
      implicits_lookup[reg] = implicit_operand_t(reg, Operand::OP_AC_WRITE);
    }
  }

  if(is_cs_cflow_ins(insn)) {
    implicits_lookup[CAPSTONE_PC_REG] = implicit_operand_t(CAPSTONE_PC_REG, Operand::OP_AC_WRITE);
  }

  verbose_noeol(4, "\t\tList of implicit operands for instruction '%s %s': [ ",
                insn->mnemonic, insn->op_str);
  implicits.clear();
  for(auto &kv: implicits_lookup) {
    verbose_noeol(4, "%s (%s%s) ", 
                  cs_reg_name(dis, kv.second.reg),
                  kv.second.rw & Operand::OP_AC_READ  ? "r" : "",
                  kv.second.rw & Operand::OP_AC_WRITE ? "w" : "");
    implicits.push_back(kv.second);
  }
  verbose(4, "]");

  return 0;
#else
  implicits.clear();
  print_warn("Implicit operand detection not supported for Capstone versions < 4.0");

  return 0;
#endif
}


std::string
Operand::to_str()
{
  std::string s;

  s = "?";
  if(type == Operand::OP_TYPE_REG) {
    if(reg.type == Operand::OP_REGTYPE_GP) {
      s = std::string(gpreg_names[arch_gpreg_idx(reg.idx)]);
    } else if(reg.type == Operand::OP_REGTYPE_FP) {
      s = std::string(fpreg_names[reg.idx]);
    } else if(reg.type == Operand::OP_REGTYPE_SIMD) {
      s = std::string(simdreg_names[reg.idx]);
    } else if(reg.type == Operand::OP_REGTYPE_NONE) {
      s = "reg_none";
    }
  } else if(type == Operand::OP_TYPE_MEM) {
    s = to_string(mem.addr, 1);
  } else if(type == Operand::OP_TYPE_IMM) {
    s = to_string(imm);
  } else if(type == Operand::OP_TYPE_FP) {
    s = std::to_string(fp);
  } else if(type == Operand::OP_TYPE_TOS) {
    s = "[stack";
    if(stack_offset >= 0) s+= "+";
    s += to_string((int)stack_offset);
    s += "]";
  } else if(type == Operand::OP_TYPE_NONE) {
    s = "op_none";
  }

  return s;
}


static Operand*
find_reg_operand(std::vector<Operand> &ops, op_reg r)
{
  for(auto &op: ops) {
    if(op.type != Operand::OP_TYPE_REG) continue;
    if((op.reg.idx == r.idx) && (op.reg.type == r.type)) return &op;
  }

  return NULL;
}


static Operand*
find_mem_dependency(std::vector<Operand> &ops, op_reg r)
{
  if(r.type != Operand::OP_REGTYPE_GP) return NULL;

  for(auto &op: ops) {
    if(op.type != Operand::OP_TYPE_MEM) continue;
    if((op.mem.segment.idx == r.idx)
       || (op.mem.base.idx == r.idx)
       || (op.mem.index.idx == r.idx)) {
      return &op;
    }
  }

  return NULL;
}


static bool
is_cs_cflow_group(uint8_t g)
{
  return (g == CS_GRP_JUMP) || (g == CS_GRP_CALL) || (g == CS_GRP_RET);
}


static bool
is_cs_cflow_ins(cs_insn *insn)
{
  size_t i;

  for(i = 0; i < insn->detail->groups_count; i++) {
    if(is_cs_cflow_group(insn->detail->groups[i])) {
      return true;
    }
  }

  return false;
}


static int
init_capstone()
{
  if(cs_open(CAPSTONE_ARCH, CAPSTONE_MODE, &dis) != CS_ERR_OK) {
    fprintf(stderr, "Failed to initialize Capstone\n");
    return -1;
  }

  cs_option(dis, CS_OPT_DETAIL, CS_OPT_ON); /* Needed to parse operands */

  return 0;
}


static int
init_keystone()
{
  if(ks_open(KEYSTONE_ARCH, KEYSTONE_MODE, &ks) != KS_ERR_OK) {
    fprintf(stderr, "Failed to initialize Keystone\n");
    return -1;
  }

  return 0;
}


std::pair<std::string, std::string>
disasm_one(std::string &bytes, insn_props_t *props, uint64_t addr)
{
  cs_insn *insn;
  size_t n;
  const uint8_t *pc;
  std::string mnemonic, op_str;

  if(!capstone_inited) {
    if(init_capstone() < 0) return std::pair<std::string, std::string>("", "");
    capstone_inited = true;
  }

  insn = cs_malloc(dis);
  if(!insn) {
    print_err("Out of memory");
    return std::pair<std::string, std::string>("", "");
  }

  pc   = (const uint8_t*)bytes.data();
  n    = bytes.size();
  if(!cs_disasm_iter(dis, &pc, &n, &addr, insn)) {
    print_err("Disassembly error: %s", cs_strerror(cs_errno(dis)));
    cs_free(insn, 1);
    return std::pair<std::string, std::string>("", "");
  }

  if(props) {
    props->is_cflow = is_cs_cflow_ins(insn);
  }

  mnemonic = std::string(insn->mnemonic);
  op_str   = std::string(insn->op_str);

  cs_free(insn, 1);

  return std::pair<std::string, std::string>(mnemonic, op_str);
}


static void
find_mem_dependencies(std::vector<Operand> &ops)
{
  size_t i;
  unsigned reg_idx;

  for(auto &op: ops) {
    op.depends.clear();
    op.affects.clear();
  }

  for(auto &mem_op: ops) {
    if(mem_op.type != Operand::OP_TYPE_MEM) continue;

    for(auto &dep_op: ops) {
      if(dep_op.type != Operand::OP_TYPE_REG) continue;
      if(dep_op.reg.type == Operand::OP_REGTYPE_NONE) continue;

      if((dep_op.reg.idx == mem_op.mem.segment.idx)
         || (dep_op.reg.idx == mem_op.mem.base.idx)
         || (dep_op.reg.idx == mem_op.mem.index.idx)) {

        dep_op.affects.push_back(&mem_op);
      }
    }
  }

  for(auto &mem_op: ops) {
    if(mem_op.type != Operand::OP_TYPE_MEM) continue;

    for(i = 0; i < gpreg_count; i++) {
      reg_idx = gpregs[i];

      if((reg_idx == mem_op.mem.segment.idx)
         || (reg_idx == mem_op.mem.base.idx)
         || (reg_idx == mem_op.mem.index.idx)) {
        mem_op.depends.push_back(reg_idx);
      }
    }
  }
}


int
disasm_operands_one(std::string &bytes, std::vector<Operand> &ops, 
                    state_t *state, bool track_implicit, uint64_t addr)
{
  cs_insn *insn;
  size_t n;
  const uint8_t *pc;

  if(!capstone_inited) {
    if(init_capstone() < 0) return -1;
    capstone_inited = true;
  }

  insn = cs_malloc(dis);
  if(!insn) {
    print_err("Out of memory");
    return -1;
  }

  pc = (const uint8_t*)bytes.data();
  n  = bytes.size();
  if(!cs_disasm_iter(dis, &pc, &n, &addr, insn)) {
    print_err("Disassembly error: %s", cs_strerror(cs_errno(dis)));
    cs_free(insn, 1);
    return -1;
  }

#if defined(__x86__)
  if(disasm_operands_x86(insn, ops, state, track_implicit) < 0) {
    print_err("Failed to parse instruction operands");
    cs_free(insn, 1);
    return -1;
  }
  apply_capstone_workarounds_x86(insn, ops);
#else
  #error "Unsupported architecture"
#endif

  find_mem_dependencies(ops);

  cs_free(insn, 1);

  verbose_noeol(4, "\t\tList of operands for instruction '%s %s': [ ",
                insn->mnemonic, insn->op_str);
  for(auto &op: ops) {
    verbose_noeol(4, "%s (%s%s) ", 
                  op.to_str().c_str(),
                  op.access & Operand::OP_AC_READ  ? "r" : "",
                  op.access & Operand::OP_AC_WRITE ? "w" : "");
  }
  verbose(4, "]");

  return 0;
}


int
parse_operands_one(std::string &insn, std::vector<Operand> &ops, 
                   state_t *state, bool track_implicit, uint64_t addr)
{
  std::string bytes;
  unsigned char *encode;
  size_t count, size;

  if(!keystone_inited) {
    if(init_keystone() < 0) return -1;
    keystone_inited = true;
  }

  if(ks_asm(ks, insn.c_str(), 0, &encode, &size, &count) != KS_ERR_OK) {
    fprintf(stderr, "Failed to assemble instruction '%s' (error = %u)\n", insn.c_str(), ks_errno(ks));
    ks_close(ks);
    return -1;
  }

  bytes = std::string((char*)encode, size);
  ks_free(encode);

  verbose(3, "Assembled '%s': %s", insn.c_str(), bin2hex(bytes).c_str());

  return disasm_operands_one(bytes, ops, state, track_implicit, addr);
}


void
disasm_update_pc(uintptr_t pc, std::string &insn)
{
  disasm_pc      = pc;
  disasm_next_pc = pc + insn.size();
}


void
compute_mem_addr(Operand &op, state_t *state)
{
  int j;

  /* XXX: segment currently ignored */

  op.mem.addr = 0;
  op.mem.underflow = false;

  /* Add base if applicable */
  if(op.mem.base.type != Operand::OP_REGTYPE_NONE) {
    j = arch_gpreg_idx(op.mem.base.idx);
    assert(op.mem.base.type == Operand::OP_REGTYPE_GP && j >= 0);
    if(op.mem.base.idx == PC_REG) {
      /* Fix rip-relative addresses so they're the same when we fuzz operands
       * and when we run the instruction under test. The next pc is the one
       * directly after the analyzed instruction. */
      op.mem.addr += disasm_next_pc;
    } else {
      op.mem.addr += state->gpregs[j];
    }
  }

  /* Add index*scale if applicable */
  if(op.mem.index.type != Operand::OP_REGTYPE_NONE) {
    j = arch_gpreg_idx(op.mem.index.idx);
    assert(op.mem.index.type == Operand::OP_REGTYPE_GP && j >= 0);
    op.mem.addr += state->gpregs[j]*op.mem.scale;
  }

  /* Add displacement if applicable */
  if((op.mem.disp < 0) && ((uint64_t)-op.mem.disp > op.mem.addr)) op.mem.underflow = true;
  op.mem.addr += op.mem.disp;
}


int
disasm_init(std::list<std::string> &insns)
{
  if(!capstone_inited) {
    if(init_capstone() < 0) return -1;
    capstone_inited = true;
  }
  if(!keystone_inited) {
    if(init_keystone() < 0) return -1;
    keystone_inited = true;
  }

  return 0;
}


void
disasm_fini()
{
  if(capstone_inited) cs_close(&dis);
  if(keystone_inited) ks_close(ks);
}

