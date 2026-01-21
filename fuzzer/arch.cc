#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <sys/ptrace.h>
#include <sys/reg.h>
#include <sys/types.h>
#include <sys/user.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <unistd.h>
#include <errno.h>
#include <assert.h>

#include <list>
#include <string>
#include <vector>
#include <unordered_map>

#include "log.h"
#include "insfuzz.h"
#include "disasm.h"
#include "iface_ptrace.h"
#include "arch.h"

char  *cflow_target_buf    = NULL;
size_t cflow_target_buf_sz = 0;

/******************************************************************************
 *                  Architecture-dependent definitions                        *
 ******************************************************************************/

#if defined(__x86__)

  /* st0-st7 register stack for the x87 FPU */
  const unsigned fpregs[]   = { ST0, ST1, ST2, ST3, ST4, ST5, ST6, ST7 };
  char const *fpreg_names[] = { "st0", "st1", "st2", "st3", "st4", "st5", "st6", "st7" };
  const std::unordered_map<unsigned, fpreg_t> fpreg_defaults = {
    {ST0, {0,0}}, {ST1, {0,0}}, {ST2, {0,0}}, {ST3, {0,0}}, 
    {ST4, {0,0}}, {ST5, {0,0}}, {ST6, {0,0}}, {ST7, {0,0}}
  };

  #if defined(__x86_64__)
    const unsigned gpregs[]   = { R15,   R14,      R13,   R12,   RBP,   RBX,   R11,   R10, 
                                  R9,    R8,       RAX,   RCX,   RDX,   RSI,   RDI,   RIP, 
                                  CS,    EFLAGS,   RSP,   SS,    DS,    ES,    FS,    GS };
    char const *gpreg_names[] = { "r15", "r14",    "r13", "r12", "rbp", "rbx", "r11", "r10",
                                  "r9",  "r8",     "rax", "rcx", "rdx", "rsi", "rdi", "rip",
                                  "cs",  "eflags", "rsp", "ss",  "ds",  "es",  "fs",  "gs" };
    const std::unordered_map<unsigned, gpreg_t> gpreg_defaults = {
      {R15, 0}, {R14, 0}, {R13, 0}, {R12, 0}, {RBX, 0}, {R11, 0}, {R10, 0}, {R9,  0}, 
      {R8,  0}, {RAX, 0}, {RCX, 0}, {RDX, 0}, {RSI, 0}, {RDI, 0}, {EFLAGS, FLAGS_ZERO}
    };
    const std::unordered_map<unsigned, bool> predicate_gpregs = {
      {EFLAGS, true}, {RCX, true}
    };

    const unsigned simdregs[]   = { XMM0, XMM1, XMM2,  XMM3,  XMM4,  XMM5,  XMM6,  XMM7,
                                    XMM8, XMM9, XMM10, XMM11, XMM12, XMM13, XMM14, XMM15 };
    char const *simdreg_names[] = { "xmm0", "xmm1", "xmm2",  "xmm3",  "xmm4",  "xmm5",  "xmm6",  "xmm7",
                                    "xmm8", "xmm9", "xmm10", "xmm11", "xmm12", "xmm13", "xmm14", "xmm15" };
    const std::unordered_map<unsigned, simdreg_t> simdreg_defaults = {
      {XMM0,  {0,0}}, {XMM1,  {0,0}}, {XMM2,  {0,0}}, {XMM3,  {0,0}}, 
      {XMM4,  {0,0}}, {XMM5,  {0,0}}, {XMM6,  {0,0}}, {XMM7,  {0,0}},
      {XMM8,  {0,0}}, {XMM9,  {0,0}}, {XMM10, {0,0}}, {XMM11, {0,0}}, 
      {XMM12, {0,0}}, {XMM13, {0,0}}, {XMM14, {0,0}}, {XMM15, {0,0}}
    };

  #elif defined(__i386__)
    const unsigned gpregs[]   = { EBX,   ECX,   EDX,   ESI,   EDI,   EBP,      EAX,   DS, 
                                  ES,    FS,    GS,    EIP,   CS,    EFL,      UESP,  SS };
    char const *gpreg_names[] = { "ebx", "ecx", "edx", "esi", "edi", "ebp",    "eax", "ds",
                                  "es",  "fs",  "gs",  "eip", "cs",  "eflags", "esp", "ss"};
    const std::unordered_map<unsigned, gpreg_t> gpreg_defaults = {
      {EBX, 0}, {ECX, 0}, {EDX, 0}, {ESI, 0}, {EDI, 0}, {EAX, 0}, {EFL, FLAGS_ZERO}
    }
    const std::unordered_map<unsigned, bool> predicate_gpregs = {
      {EFL, true}, {ECX, true}
    };

    const unsigned simdregs[]   = { XMM0, XMM1, XMM2,  XMM3,  XMM4,  XMM5,  XMM6,  XMM7 };
    char const *simdreg_names[] = { "xmm0", "xmm1", "xmm2",  "xmm3",  "xmm4",  "xmm5",  "xmm6",  "xmm7" };
    const std::unordered_map<unsigned, simdreg_t> simdreg_defaults = {
      {XMM0,  {0,0}}, {XMM1,  {0,0}}, {XMM2,  {0,0}}, {XMM3,  {0,0}}, 
      {XMM4,  {0,0}}, {XMM5,  {0,0}}, {XMM6,  {0,0}}, {XMM7,  {0,0}},
    };

  #endif

#else
  #error "Unsupported architecture"
#endif

size_t gpreg_count    = sizeof(gpregs)/sizeof(*gpregs);
size_t fpreg_count    = sizeof(fpregs)/sizeof(*fpregs);
size_t simdreg_count  = sizeof(simdregs)/sizeof(*simdregs);


/******************************************************************************
 *                    Architecture-dependent functions                        *
 ******************************************************************************/

#if defined(__x86_64__)
int
arch_get_regs(state_t *state, int pid)
{
  return ptrace_get_regs(state, pid);
}


static int
arch_mmap(memaddr_t *addr, unsigned npages, int flags, int pid)
{
  return ptrace_mmap(addr, npages, flags, pid);
}


int
arch_get_mem(state_t *state, std::vector<Operand> &ops, int pid, bool stack_get)
{
  return ptrace_get_mem(state, ops, pid, stack_get);
}

#elif defined(__i386__)
int arch_get_regs   (state_t *state, int pid)                                            { return -1; }
int arch_get_mem    (state_t *state, std::vector<Operand> &ops, int pid, bool stack_get) { return -1; }

#else
  #error "Unsupported architecture"
#endif


/******************************************************************************
 *                     Architecture-neutral functions                         *
 ******************************************************************************/

SuperReg::SuperReg()
{
  _size = 0;
  memset(&_val, 0, sizeof(_val));
}


SuperReg&
SuperReg::operator=(const uint64_t &r)
{
  _val.val[0] = r;
  _size = sizeof(r);

  return *this;
}


SuperReg&
SuperReg::operator=(const reg128_t &r)
{
  _val.val[0] = r.val[0];
  _val.val[1] = r.val[1];
  _size = sizeof(r);

  return *this;
}


SuperReg&
SuperReg::operator=(const reg256_t &r)
{
  _val.val[0] = r.val[0];
  _val.val[1] = r.val[1];
  _val.val[2] = r.val[2];
  _val.val[3] = r.val[3];
  _size = sizeof(r);

  return *this;
}


SuperReg&
SuperReg::operator=(const reg512_t &r)
{
  _val.val[0] = r.val[0];
  _val.val[1] = r.val[1];
  _val.val[2] = r.val[2];
  _val.val[3] = r.val[3];
  _val.val[4] = r.val[4];
  _val.val[5] = r.val[5];
  _val.val[6] = r.val[6];
  _val.val[7] = r.val[7];
  _size = sizeof(r);

  return *this;
}


bool
SuperReg::operator==(const SuperReg &r) const
{
  return _val == r._val;
}


SuperReg&
SuperReg::operator<<=(const unsigned n)
{
  unsigned i;

  i = n;
  while(i--) {
    _val.val[7] <<= 1;
    _val.val[7] |= (_val.val[6] >> (8*sizeof(_val.val[6]) - 1));
    _val.val[6] <<= 1;
    _val.val[6] |= (_val.val[5] >> (8*sizeof(_val.val[5]) - 1));
    _val.val[5] <<= 1;
    _val.val[5] |= (_val.val[4] >> (8*sizeof(_val.val[4]) - 1));
    _val.val[4] <<= 1;
    _val.val[4] |= (_val.val[3] >> (8*sizeof(_val.val[3]) - 1));
    _val.val[3] <<= 1;
    _val.val[3] |= (_val.val[2] >> (8*sizeof(_val.val[2]) - 1));
    _val.val[2] <<= 1;
    _val.val[2] |= (_val.val[1] >> (8*sizeof(_val.val[1]) - 1));
    _val.val[1] <<= 1;
    _val.val[1] |= (_val.val[0] >> (8*sizeof(_val.val[0]) - 1));
    _val.val[0] <<= 1;
  }

  return *this;
}


SuperReg&
SuperReg::operator>>=(const unsigned n)
{
  unsigned i;

  i = n;
  while(i--) {
    _val.val[0] >>= 1;
    _val.val[0] |= (_val.val[1] << (8*sizeof(_val.val[1]) - 1));
    _val.val[1] >>= 1;
    _val.val[1] |= (_val.val[2] << (8*sizeof(_val.val[2]) - 1));
    _val.val[2] >>= 1;
    _val.val[2] |= (_val.val[3] << (8*sizeof(_val.val[3]) - 1));
    _val.val[3] >>= 1;
    _val.val[3] |= (_val.val[4] << (8*sizeof(_val.val[4]) - 1));
    _val.val[4] >>= 1;
    _val.val[4] |= (_val.val[5] << (8*sizeof(_val.val[5]) - 1));
    _val.val[5] >>= 1;
    _val.val[5] |= (_val.val[6] << (8*sizeof(_val.val[6]) - 1));
    _val.val[6] >>= 1;
    _val.val[6] |= (_val.val[7] << (8*sizeof(_val.val[7]) - 1));
    _val.val[7] >>= 1;
  }

  return *this;
}


SuperReg&
SuperReg::operator|=(const SuperReg &r)
{
  _val.val[0] |= r._val.val[0];
  _val.val[1] |= r._val.val[1];
  _val.val[2] |= r._val.val[2];
  _val.val[3] |= r._val.val[3];
  _val.val[4] |= r._val.val[4];
  _val.val[5] |= r._val.val[5];
  _val.val[6] |= r._val.val[6];
  _val.val[7] |= r._val.val[7];

  return *this;
}


SuperReg&
SuperReg::operator|=(const uint64_t &r)
{
  _val.val[0] |= r;

  return *this;
}


SuperReg&
SuperReg::operator&=(const SuperReg &r)
{
  _val.val[0] &= r._val.val[0];
  _val.val[1] &= r._val.val[1];
  _val.val[2] &= r._val.val[2];
  _val.val[3] &= r._val.val[3];
  _val.val[4] &= r._val.val[4];
  _val.val[5] &= r._val.val[5];
  _val.val[6] &= r._val.val[6];
  _val.val[7] &= r._val.val[7];

  return *this;
}


SuperReg&
SuperReg::operator&=(const uint64_t &r)
{
  _val.val[0] &= r;

  return *this;
}


unsigned char
SuperReg::bit(unsigned i)
{
  unsigned j, bits;

  bits = 8*sizeof(_val.val[0]);
  j = i / bits;
  i = i % bits;

  return (unsigned char)((_val.val[j] >> i) & 1);
}


unsigned char
SuperReg::byte(unsigned i)
{
  unsigned j;

  j = i / sizeof(_val.val[0]);
  i = i % sizeof(_val.val[0]);

  return (unsigned char)((_val.val[j] >> 8*i) & 0xff);
}


void
SuperReg::flip_bit(unsigned i)
{
  unsigned j, bits;

  bits = 8*sizeof(_val.val[0]);
  j = i / bits;
  i = i % bits;

  _val.val[j] ^= ((uint64_t)1 << i);
}


reg256_t
SuperReg::to_reg256()
{
  reg256_t r;

  r.val[0] = _val.val[0];
  r.val[1] = _val.val[1];
  r.val[2] = _val.val[2];
  r.val[3] = _val.val[3];

  return r;
}


std::string
SuperReg::to_str()
{
  size_t i, n;
  std::string s;

  s = "";
  n = _size/sizeof(_val.val[0]);
  for(i = 0; i < n; i++) {
    s += std::to_string(_val.val[i]);
  }

  return s;
}


bool
SuperReg::is_max()
{
  unsigned i;

  for(i = 0; i < _size; i++) {
    if(byte(i) != 0xff) return false;
  }

  return true;
}


int
arch_init(int pid)
{
  memaddr_t addr;
  size_t sz;
  int flags;
  const unsigned npages = 10000;

  addr  = 0;
  sz    = getpagesize()*npages;
  flags = MAP_ANONYMOUS | MAP_PRIVATE;
  if(arch_mmap(&addr, npages, flags, pid) < 0) return -1;

  cflow_target_buf    = (char*)addr;
  cflow_target_buf_sz = sz;

  verbose(3, "Mapping control transfers to region @ 0x%jx (%zu bytes)", 
          (uintptr_t)cflow_target_buf, cflow_target_buf_sz);
  
  return 0;
}


void
copy_state(state_t *s1, state_t *s2)
{
  memcpy(s2->gpregs,   s1->gpregs,   sizeof(s2->gpregs));
  memcpy(s2->fpregs,   s1->fpregs,   sizeof(s2->fpregs));
  memcpy(s2->simdregs, s1->simdregs, sizeof(s2->simdregs));

  s2->mem = s1->mem;
  s2->tos = s1->tos;
}


void
dump_mem(state_t *state, int pid, memaddr_t addr, unsigned sz)
{
  unsigned i, j, n;
  std::vector<Operand> tmp = { Operand() };

  n = sz/sizeof(memval_t);
  if(sz % sizeof(memval_t)) n += 1;

  for(i = 0; i < n; i++) {
    tmp.back().type = Operand::OP_TYPE_MEM;
    tmp.back().size = sizeof(memval_t);
    tmp.back().mem.addr = addr;

    if(arch_get_mem(state, tmp, pid) == 0) {
      printf("0x%016jx:", addr);
      for(j = 0; j < sizeof(memval_t); j++) {
        if(!(j % 4)) printf(" ");
        printf("%02x", ((uint8_t*)&state->mem[addr])[j]);
      }
      printf("\n");
    }

    addr += sizeof(memval_t);
  }
}


int
arch_get_gpreg(state_t *state, unsigned reg, int pid)
{
  int i;

  i = arch_gpreg_idx(reg);
  if(i < 0) return -1;

  state->gpregs[i] = (gpreg_t)ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*reg, NULL);

  return 0;
}


gpreg_t
arch_get_gpreg_val(state_t *state, unsigned reg)
{
  int i;

  i = arch_gpreg_idx(reg);
  if(i < 0) {
    print_err("Failed to get register value, invalid id %u", reg);
    return 0;
  }

  return state->gpregs[i];
}


memval_t
arch_get_mem_val(state_t *state, memaddr_t addr)
{
  return state->mem[addr];
}


int
arch_get_tos(state_t *state, int8_t offset, int pid)
{
  std::vector<Operand> tmp = { Operand() };

  tmp.back().type = Operand::OP_TYPE_TOS;
  tmp.back().size = sizeof(memval_t);
  tmp.back().mem.addr = 0;
  tmp.back().stack_offset = offset;

  return arch_get_mem(state, tmp, pid, true);
}


memval_t
arch_get_tos_val(state_t *state)
{
  return state->tos;
}


SuperReg
arch_get_val(state_t *state, Operand &op)
{
  SuperReg r;

  r = 0;
  switch(op.type) {
  case Operand::OP_TYPE_REG:
    /* TODO: support other register types */
    if(op.reg.type == Operand::OP_REGTYPE_GP) {
      r = arch_get_gpreg_val(state, op.reg.idx);
    }
    break;

  case Operand::OP_TYPE_MEM:
    r = arch_get_mem_val(state, op.mem.addr);
    break;

  case Operand::OP_TYPE_TOS:
    r = arch_get_tos_val(state);
    break;

  /* TODO: support FP */
  case Operand::OP_TYPE_FP:
  case Operand::OP_TYPE_IMM:
  default:
    break;
  }

  return r;
}


int
arch_put_gpreg(state_t *state, unsigned reg, gpreg_t val, int pid)
{
  int i;
  long ret;

  i = arch_gpreg_idx(reg);
  if(i < 0) return -1;

  ret = ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*reg, (void*)val);

  if(ret == 0) {
    state->gpregs[i] = val;
  } else {
    return -1;
  }

  return 0;
}


int
arch_put_mem(state_t *state, memaddr_t addr, memval_t val, int pid, bool stack_put)
{
  long ret;
  gpreg_t sp;

  sp = arch_get_gpreg_val(state, SP_REG);
  if(!sp) {
    print_err("Unexpected stack pointer value: 0x%jx", sp);
    return -1;
  }

  if(stack_put) {
    /* For stack put, addr is a signed stack offset cast to memaddr_t */
    verbose(4, "\t\tstack write: 0x%jx @ addr=0x%jx (sp=0x%jx, offset=%hd)", 
            val, sp + (int8_t)addr, sp, (int8_t)addr);
    addr = sp + (int8_t)addr;
  }

  ret = ptrace(PTRACE_POKEDATA, pid, (void*)addr, (void*)val);

  if(ret == 0) {
    state->mem[addr] = val;
    if(stack_put) {
      state->tos = val;
    }
  } else {
    print_err("Failed to write memory value 0x%jx at address 0x%jx", val, addr);
    return -1;
  }

  //printf("put mem: 0x%jx @ addr=0x%jx\n", val, addr);
  //dump_mem(state, pid, addr-32, 64);

  return 0;
}


int
arch_put_mem(state_t *state, Operand &op, memval_t val, int pid)
{
  if(op.type != Operand::OP_TYPE_MEM) return -1;

  return arch_put_mem(state, op.mem.addr, val, pid);
}


int
arch_put_tos(state_t *state, int8_t offset, memval_t val, int pid)
{
  return arch_put_mem(state, (memaddr_t)offset, val, pid, true);
}


int
arch_put_insn(state_t *state, std::string insn, uintptr_t pc, int pid)
{
  size_t i;
  int j;
  long ret;
  uintptr_t data;

  j = arch_gpreg_idx(PC_REG);
  if(j < 0) return -1;

  //printf("put insn: 0x%jx\n", pc);

  /* Prepare instruction to single-step */
  while(insn.size() % sizeof(data)) insn += INSN_PADDING;

  for(i = 0; i < insn.size(); i += sizeof(data)) {
    memcpy(&data, insn.data()+i, sizeof(data));

    ret = ptrace(PTRACE_POKETEXT, pid, (void*)(pc + i), (void*)data);

    if(ret == 0) {
      if(state) state->gpregs[j] = (memval_t)pc;
    } else {
      return -1;
    }
  }

  return 0;
}


int
arch_put(state_t *state, Operand &op, SuperReg &val, int pid)
{
  switch(op.type) {
  case Operand::OP_TYPE_REG:
    /* TODO: support other register types, like SIMD */
    if(op.reg.type == Operand::OP_REGTYPE_GP) {
      return arch_put_gpreg(state, op.reg.idx, val.to_uint64(), pid);
    }
    break;

  case Operand::OP_TYPE_MEM:
    return arch_put_mem(state, op, val.to_uint64(), pid);

  case Operand::OP_TYPE_TOS:
    return arch_put_tos(state, op.stack_offset, val.to_uint64(), pid);

  /* TODO: support FP */
  case Operand::OP_TYPE_FP:
  case Operand::OP_TYPE_IMM:
  default:
    break;
  }

  return -1;
}


int
arch_set_gpregs(state_t *state, 
                std::unordered_map<unsigned, gpreg_t> &vals, int pid)
{
  long ret;

  for(auto &kv: vals) {
    ret = ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*kv.first, (void*)kv.second);
    if(ret < 0) {
      return -1;
    }
  }

  return arch_get_regs(state, pid);
}


int
arch_clear_regs(state_t *state, int pid)
{
  long ret;
  user_fpregs_struct ufpregs;
  fpreg_t fpval;
  simdreg_t simdval;

  for(auto &kv: gpreg_defaults) {
    ret = ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*kv.first, (void*)kv.second);
    if(ret < 0) {
      return -1;
    }
  }

  if(ptrace(PTRACE_GETFPREGS, pid, NULL, &ufpregs) < 0) return -1;

  for(auto &kv: fpreg_defaults) {
    fpval = kv.second;
    memcpy(&ufpregs.st_space[kv.first*FPREG_SIZE/sizeof(unsigned)], &fpval, FPREG_SIZE);
  }

  for(auto &kv: simdreg_defaults) {
    simdval = kv.second;
    memcpy(&ufpregs.xmm_space[kv.first*SIMDREG_SIZE/sizeof(unsigned)], &simdval, SIMDREG_SIZE);
  }

  if(ptrace(PTRACE_SETFPREGS, pid, NULL, &ufpregs) < 0) return -1;

  return arch_get_regs(state, pid);
}


int
arch_clear_mem(state_t *state, std::vector<Operand> &ops, int pid)
{
  for(auto &op: ops) {
    if(op.type == Operand::OP_TYPE_MEM) {
      if(arch_put_mem(state, op, 0, pid) < 0) return -1;
    }
  }

  return 0;
}


int
arch_clear_tos(state_t *state, std::vector<Operand> &ops, int pid)
{
  for(auto &op: ops) {
    if(op.type == Operand::OP_TYPE_TOS) {
      return arch_put_tos(state, op.stack_offset, 0, pid);
    }
  }

  return 0;
}


int
arch_gpreg_idx(unsigned reg)
{
  unsigned i;
  static std::unordered_map<unsigned, unsigned> idx_cache;

  if(idx_cache.count(reg)) return idx_cache[reg];

  for(i = 0; i < gpreg_count; i++) {
    if(gpregs[i] == reg) {
      idx_cache[reg] = i;
      return (int)i;
    }
  }

  return -1;
}

