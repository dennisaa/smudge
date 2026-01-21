#ifndef SMUDGE_DISASM_H
#define SMUDGE_DISASM_H

#include <stdint.h>

#include <set>
#include <list>
#include <string>
#include <vector>
#include <utility>

#include <capstone/capstone.h>

#include "arch.h"

struct op_reg {
  unsigned idx;
  unsigned type;
};

struct op_mem {
  op_reg   segment;
  op_reg   base;
  op_reg   index;
  int      scale;
  int64_t  disp;
  uint64_t addr;      /* Full resolved addr */
  bool     underflow; /* True if negative displacement caused address underflow */
};

struct op_summary_t {
  unsigned access;
  bool     implicit;
  bool     predicate;
  bool     flags;
  uint8_t  size;
  std::set<std::string>::iterator name;
};

struct insn_props_t {
  bool                      is_cflow;
  std::vector<op_summary_t> op_summary;
};

class Operand {
public:
  enum OperandType {
    OP_TYPE_NONE = 0,
    OP_TYPE_REG  = 1,
    OP_TYPE_IMM  = 2,
    OP_TYPE_MEM  = 3,
    OP_TYPE_FP   = 4,
    OP_TYPE_TOS  = 5  /* top of stack */
  };

  enum OperandRegType {
    OP_REGTYPE_NONE = 0,
    OP_REGTYPE_GP   = 1,
    OP_REGTYPE_FP   = 2,
    OP_REGTYPE_SIMD = 3
  };

  enum OperandAccess {
    OP_AC_READ  = 1,
    OP_AC_WRITE = 2
  };

  Operand() : index(-1), access(0), do_not_fuzz(false), implicit(false), predicate(false), flags(false), fuzz_bit(-1), 
              type(OP_TYPE_NONE), size(0), offset(0), stack_offset(0), imm(0), mem(), reg(), fp(0.0), 
              depends(), affects() {}

  /* XXX: Note that this copy constructor simply copies the affects list, which 
   * contains pointers to other Operands. Using these pointers from the copied 
   * Operand is not necessarily safe or correct. This may need fixing in the future 
   * if such a use case arises. */
  Operand(const Operand &op) : index(op.index), access(op.access), do_not_fuzz(op.do_not_fuzz), implicit(op.implicit), 
                               predicate(op.predicate), flags(op.flags), fuzz_bit(op.fuzz_bit), 
                               type(op.type), size(op.size), offset(op.offset), stack_offset(op.stack_offset), 
                               imm(op.imm), mem(op.mem), reg(op.reg), fp(op.fp), 
                               depends(op.depends), affects(op.affects) {}

  std::string to_str();

  bool is_gpreg()           { return (type == OP_TYPE_REG) && (reg.type == OP_REGTYPE_GP); }
  bool is_gpreg(unsigned r) { return is_gpreg() && (reg.idx == r); }
  bool is_pc()              { return is_gpreg() && (reg.idx == PC_REG); }
  bool is_sp()              { return is_gpreg() && (reg.idx == SP_REG); }

  bool is_read()    { return access & OP_AC_READ;  }
  bool is_written() { return access & OP_AC_WRITE; }

  int      index;  /* Operand index (Capstone's order) or -1 for implicit */
  uint8_t  access;
  bool     do_not_fuzz;
  bool     implicit;
  bool     predicate;
  bool     flags;
  int      fuzz_bit;
  uint8_t  type;
  uint8_t  size;
  uint8_t  offset; /* Registers like ah on x86 start at an offset within a larger register.
                    * We need to know about that when fuzzing. */
  int8_t   stack_offset;
  uint64_t imm;
  op_mem   mem;
  op_reg   reg;
  double   fp;

  /* Memory operands may depend on other operands or registers. We track these
   * dependencies here. For example:
   *   mov [eax], eax   ; fuzzing eax changes address [eax], so
   *                      [eax] depends on eax and eax affects [eax]
   *   mov eax, [eax]   ; fuzzing memory at [eax] does not affect eax, so
   *                      eax doesn't depend on [eax] and [eax] doesn't affect eax
   */
  std::list<gpreg_t>  depends;
  std::list<Operand*> affects;
};

std::pair<std::string, std::string> disasm_one (std::string &bytes, insn_props_t *props = NULL, uint64_t addr = 0);
int disasm_operands_one (std::string &bytes, std::vector<Operand> &ops, state_t *state, bool track_implicit = true, uint64_t addr = 0);

int parse_operands_one (std::string &insn, std::vector<Operand> &ops, state_t *state, bool track_implicit = true, uint64_t addr = 0);

void disasm_update_pc (uintptr_t pc, std::string &insn);
void compute_mem_addr (Operand &op, state_t *state);

int  disasm_init(std::list<std::string> &insns);
void disasm_fini();

#endif /* SMUDGE_DISASM_H */
