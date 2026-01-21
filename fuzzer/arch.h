#ifndef SMUDGE_ARCH_H
#define SMUDGE_ARCH_H

#include <stdint.h>
#include <stddef.h>
#include <sys/reg.h>

#include <list>
#include <vector>
#include <string>
#include <unordered_map>
#include <limits>

class Operand; /* Forward declaration, see disasm.h */

/* Used to determine size of register arrays in state_t (below) */
#define MAX_GPREGS   32 
#define MAX_FPREGS   8
#define MAX_SIMDREGS 16

struct __attribute__((packed)) reg128_t { 
  uint64_t val[2];
  bool operator== (const reg128_t &r) const { return val[0] == r.val[0] && val[1] == r.val[1]; }
  bool operator!= (const reg128_t &r) const { return val[0] != r.val[0] || val[1] != r.val[1]; }
};

struct __attribute__((packed)) reg256_t { 
  uint64_t val[4];
  bool operator== (const reg256_t &r) const { return val[0] == r.val[0] && val[1] == r.val[1] && val[2] == r.val[2] && val[3] == r.val[3]; }
  bool operator!= (const reg256_t &r) const { return val[0] != r.val[0] || val[1] != r.val[1] || val[2] != r.val[2] || val[3] != r.val[3]; }
};

struct __attribute__((packed)) reg512_t { 
  uint64_t val[8];
  bool operator== (const reg512_t &r) const { return val[0] == r.val[0] && val[1] == r.val[1] && val[2] == r.val[2] && val[3] == r.val[3] 
                                                 && val[4] == r.val[4] && val[5] == r.val[5] && val[6] == r.val[6] && val[7] == r.val[7]; }
  bool operator!= (const reg512_t &r) const { return val[0] != r.val[0] || val[1] != r.val[1] || val[2] != r.val[2] || val[3] != r.val[3]
                                                 || val[4] != r.val[4] || val[5] != r.val[5] || val[6] != r.val[6] || val[7] != r.val[7]; }
};

typedef uint64_t memaddr_t;
typedef uint64_t memval_t;

#if defined(__x86_64__) || defined(__i386__)
  #define __x86__
#endif

/* Register types below are based on /usr/include/sys/user.h */
#if defined(__x86__)

  /* The x87 st0-st7 registers are 80 bits wide each, but user_fpregs_struct
   * reserves 128 bytes per register; we do the same for easy copying */
  typedef reg128_t fpreg_t;
  typedef reg128_t simdreg_t;

  #define INSN_PADDING    0xcc
  #define ASM_BREAKPOINT  asm volatile(".byte 0xcc\n")
  #define FPU_INIT        asm volatile("finit\n")

  enum fpreg_enum { ST0 = 0, ST1, ST2, ST3, ST4, ST5, ST6, ST7 };

  #if defined(__x86_64__)
    typedef unsigned long long gpreg_t;
  
    #define PC_REG          (RIP)
    #define SP_REG          (RSP)
    #define FLAGS_REG       (EFLAGS)
    #define FLAGS_MASK      0xcd5
    #define FLAGS_ZERO      0x202

    #define ANALYZER_MMAP_SRC   (R14)
    #define ANALYZER_MUNMAP_SRC (R15)
  
    #define CAPSTONE_ARCH   CS_ARCH_X86
    #define CAPSTONE_MODE   CS_MODE_64
    #define CAPSTONE_PC_REG X86_REG_RIP

    #define KEYSTONE_ARCH   KS_ARCH_X86
    #define KEYSTONE_MODE   KS_MODE_64

    enum simdreg_enum { XMM0 = 0, XMM1, XMM2,  XMM3,  XMM4,  XMM5,  XMM6,  XMM7,
                        XMM8,     XMM9, XMM10, XMM11, XMM12, XMM13, XMM14, XMM15 };

  #elif defined(__i386__)
    typedef long gpreg_t;
  
    #define PC_REG          (EIP)
    #define SP_REG          (ESP)
    #define FLAGS_REG       (EFL)
    #define FLAGS_MASK      0xcd5
    #define FLAGS_ZERO      0x202

    #define ANALYZER_MMAP_SRC   (ESI)
    #define ANALYZER_MUNMAP_SRC (EDI)
 
    #define CAPSTONE_ARCH   CS_ARCH_X86
    #define CAPSTONE_MODE   CS_MODE_32
    #define CAPSTONE_PC_REG X86_REG_EIP

    #define KEYSTONE_ARCH   KS_ARCH_X86
    #define KEYSTONE_MODE   KS_MODE_32

    enum simdreg_enum { XMM0 = 0, XMM1, XMM2,  XMM3,  XMM4,  XMM5,  XMM6,  XMM7 };

  #endif

#else
  #error "Unsupported architecture"

#endif

#define GPREG_SIZE    (sizeof(gpreg_t))
#define USER_REG_SIZE GPREG_SIZE
#define FPREG_SIZE    (sizeof(fpreg_t))
#define SIMDREG_SIZE  (sizeof(simdreg_t))
#define MEMVAL_SIZE   (sizeof(memval_t))

#define GPREG_MAX  (std::numeric_limits<gpreg_t>::max())
#define MEMVAL_MAX (std::numeric_limits<memval_t>::max())

/* When randomizing state, keep memory operands within
 * these limits. If you get lots of mmap errors while fuzzing,
 * you may need to adjust these limits. */
#if defined(__x86_64__)
  #define MEMADDR_MAX (0x800000000000UL - 4096)
  #define MEMBASE_MAX  0xc0000000 /* XXX: this could be less conservative */
#else
  #define MEMADDR_MAX  0xc0000000
  #define MEMBASE_MAX  0xc0000000 /* FIXME: this may lead to heap allocation errors, adjust downwards as needed */
#endif

#define MEMADDR_MIN 0
#define MEMBASE_MIN 0
#define MEMINDX_MIN 0
#define MEMINDX_MAX 1024

/* A faux integer type large enough to contain any type of reg/mem value.
 * Use to avoid duplicating nearly identical code for different types. 
 * Use primitive integer types when possible for performance reasons. */
class SuperReg {
public:
  SuperReg();

  SuperReg &operator= (const uint64_t &r);
  SuperReg &operator= (const reg128_t &r);
  SuperReg &operator= (const reg256_t &r);
  SuperReg &operator= (const reg512_t &r);

  bool operator== (const SuperReg &r) const;

  SuperReg &operator<<= (const unsigned n);
  SuperReg &operator>>= (const unsigned n);

  SuperReg &operator|= (const SuperReg &r);
  SuperReg &operator|= (const uint64_t &r);
  SuperReg &operator&= (const SuperReg &r);
  SuperReg &operator&= (const uint64_t &r);

  unsigned      size      () { return _size; }
  unsigned char bit       (unsigned i);
  unsigned char byte      (unsigned i);
  void          flip_bit  (unsigned i);
  uint64_t      to_uint64 () { return _val.val[0]; }
  reg256_t      to_reg256 ();
  std::string   to_str    ();
  bool          is_max    ();

private:
  reg512_t _val;
  unsigned _size;
};

/* General purpose registers */
extern const unsigned gpregs[];
extern char const    *gpreg_names[];
extern const std::unordered_map<unsigned, gpreg_t> gpreg_defaults;
extern const std::unordered_map<unsigned, bool>    predicate_gpregs;
extern size_t         gpreg_count;

/* FPU registers */
extern const unsigned fpregs[];
extern char const    *fpreg_names[];
extern const std::unordered_map<unsigned, fpreg_t> fpreg_defaults;
extern size_t         fpreg_count;

/* SIMD registers */
extern const unsigned simdregs[];
extern char const    *simdreg_names[];
extern const std::unordered_map<unsigned, simdreg_t> simdreg_defaults;
extern size_t         simdreg_count;

struct state_t {
  /* state_t.gpregs[i] stores the i-th register from user_regs_struct;
   * the global gpregs and gp_regnames arrays store the corresponding
   * offsets into user_regs_struct and register names, respectively */
  gpreg_t gpregs[MAX_GPREGS];
  fpreg_t fpregs[MAX_FPREGS];
  simdreg_t simdregs[MAX_SIMDREGS];

  /* Mapping of memory addresses read/written by the instruction
   * to values found at those addresses */
  std::unordered_map<memaddr_t, memval_t> mem;

  /* Contents at top of stack */
  memval_t tos;
};

/* When randomizing control flow instructions, keep src operands
 * within this buffer to ensure the target is valid. */
extern char  *cflow_target_buf;
extern size_t cflow_target_buf_sz;

int arch_init(int pid);

void copy_state (state_t *s1, state_t *s2);
void dump_mem   (state_t *state, int pid, memaddr_t addr, unsigned sz);

int      arch_get_gpreg     (state_t *state, unsigned reg, int pid);
gpreg_t  arch_get_gpreg_val (state_t *state, unsigned reg);
int      arch_get_regs      (state_t *state, int pid);
int      arch_get_mem       (state_t *state, std::vector<Operand> &ops, int pid, bool stack_get = false);
memval_t arch_get_mem_val   (state_t *state, memaddr_t addr);
int      arch_get_tos       (state_t *state, int8_t offset, int pid);
memval_t arch_get_tos_val   (state_t *state);
SuperReg arch_get_val       (state_t *state, Operand &op);

int arch_put_gpreg (state_t *state, unsigned reg, gpreg_t val, int pid);
int arch_put_mem   (state_t *state, memaddr_t addr, memval_t val, int pid, bool stack_put = false);
int arch_put_mem   (state_t *state, Operand &op, memval_t val, int pid);
int arch_put_tos   (state_t *state, int8_t offset, memval_t val, int pid);
int arch_put_insn  (state_t *state, std::string insn, uintptr_t pc, int pid);
int arch_put       (state_t *state, Operand &op, SuperReg &val, int pid);

int arch_set_gpregs (state_t *state, std::unordered_map<unsigned, gpreg_t> &vals, int pid);
int arch_clear_regs (state_t *state, int pid);
int arch_clear_mem  (state_t *state, std::vector<Operand> &ops, int pid);
int arch_clear_tos  (state_t *state, std::vector<Operand> &ops, int pid);

int arch_gpreg_idx (unsigned reg);

#endif /* SMUDGE_ARCH_H */

