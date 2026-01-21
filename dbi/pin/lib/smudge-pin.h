#ifndef SMUDGE_PIN_H
#define SMUDGE_PIN_H

#include <vector>

#include "pin.H"

/* Smudge API */
extern bool smudge_verbose;


typedef enum {
  SMUDGE_HOOK_INS_PRE,
  SMUDGE_HOOK_INS_FALLTHROUGH,
  SMUDGE_HOOK_INS_TAKEN_BRANCH
} smudge_ins_hook_time_t;

typedef enum {
  SMUDGE_HOOK_SYSCALL_ENTRY,
  SMUDGE_HOOK_SYSCALL_EXIT
} smudge_syscall_hook_time_t;

typedef enum {
  SMUDGE_INS_OP_TYPE_REG,
  SMUDGE_INS_OP_TYPE_MEM,
  SMUDGE_INS_OP_TYPE_IMM
} smudge_ins_op_type_t;

typedef int      ins_id_t;     /* Expect XED_ICLASS_  */
typedef uint64_t syscall_id_t;
typedef uint64_t syscall_arg_t;
typedef uint64_t syscall_ret_t;
typedef int      hook_time_t;  /* Expect SMUDGE_HOOK_ */
typedef INS      ins_descr_t;

typedef struct {
  smudge_ins_op_type_t type;
  unsigned             idx;
  bool                 implicit;
  /* The following fields are initialized by Smudge, no
   * need to configure them manually. */
  unsigned             pin_idx;
  unsigned             pin_idx_normalized;
} smudge_ins_op_t;

typedef struct {
  unsigned idx;
} smudge_syscall_op_t;

typedef std::vector<smudge_ins_op_t>     smudge_ins_op_list_t;
typedef std::vector<smudge_syscall_op_t> smudge_syscall_op_list_t;


void smudge_set_verbose(bool _verbose);

int  smudge_init (int argc, char *argv[]);
int  smudge_init (int argc, char *argv[], bool _verbose);
void smudge_fini ();

smudge_ins_op_list_t*     smudge_alloc_ins_operand_list     (unsigned len);
smudge_syscall_op_list_t* smudge_alloc_syscall_operand_list (unsigned len);
void              smudge_set_ins_operand        (smudge_ins_op_list_t *ops, unsigned n, smudge_ins_op_type_t type, unsigned idx, bool implicit);
void              smudge_set_syscall_operand    (smudge_syscall_op_list_t *ops, unsigned n, unsigned idx);

uint64_t smudge_get_cached_mem_addr(uint64_t thread_id);

/* Instruction hook callback format:
 *     void callback(ADDRINT addr, UINT32 thread_id, ...)
 *       addr     : The address of the instruction that triggered the callback
 *       thread_id: ID of the thread in which the callback occurred
 *       ...      : Operands requested in op list, one parameter per operand
 *                  Type depends on the requested operand
 *
 * Syscall entry hook callback format:
 *     void callback(UINT32 thread_id, UINT64 syscall_id, ...)
 *       thread_id : ID of the thread in which the callback occurred
 *       syscall_id: ID of the syscall that is about to execute
 *       ...       : Operands requested in op list, one parameter per operand
 *                   Type is syscall_arg_t for each operand
 *
 * Syscall exit hook callback format:
 *     void callback(UINT32 thread_id, UINT64 syscall_id, ADDRINT ret)
 *       thread_id : ID of the thread in which the callback occurred
 *       syscall_id: ID of the syscall that has executed
 *       ret       : Return value of the syscall
 *                   Type is syscall_ret_t
 *
 *     Note that syscall exit callbacks ignore the operand list, 
 *     and it is valid to set it to NULL
 */
int smudge_hook_ins       (ins_id_t ins_id, hook_time_t when, smudge_ins_op_list_t *ops, void *callback);
int smudge_unhook_ins     (ins_id_t ins_id, hook_time_t when);
int smudge_hook_syscall   (syscall_id_t syscall_nr, hook_time_t when, smudge_syscall_op_list_t *ops, void *callback);
int smudge_unhook_syscall (syscall_id_t syscall_nr, hook_time_t when);

int  smudge_info_ins (ins_id_t ins_id);

#endif /* SMUDGE_PIN_H */

