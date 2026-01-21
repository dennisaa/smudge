#include <stdlib.h>
#include <assert.h>

#include <vector>
#include <map>
#include <string>

#include "taint.h"
#include "shadow.h"
#include "util.h"
#include "smudge-pin.h"

#include "pin.H"


typedef struct {
  ins_id_t              ins_id;
  hook_time_t           when;
  smudge_ins_op_list_t* ops;
  void*                 callback;
} ins_hook_params_t;

typedef struct {
  syscall_id_t              syscall_id;
  hook_time_t               when;
  smudge_syscall_op_list_t* ops;
  void*                     callback;
} syscall_hook_params_t;


bool smudge_verbose              = false;
bool ins_info_enabled            = false;
bool ins_hooks_enabled           = false;
bool syscall_entry_hooks_enabled = false;
bool syscall_exit_hooks_enabled  = false;

std::vector<ins_hook_params_t*>     ins_hook_params;
std::vector<syscall_hook_params_t*> syscall_entry_hook_params;
std::vector<syscall_hook_params_t*> syscall_exit_hook_params;
std::vector<ins_id_t>               ins_info_ids;

#ifdef _WIN32
/* XXX NOTE: On Windows, context switches may occur within an application-level
 * system call, so that the syscall exit event does not necessarily immediately
 * follow the corresponding syscall enter (where the syscall nr is saved). Thus,
 * to correctly support Windows, you'll need to monitor for context switches to
 * group syscall enter/exit events together. The tid_to_syscall_nr map is not
 * guaranteed to work as-is for Windows.
 *
 * See also https://software.intel.com/sites/landingpage/pintool/docs/81205/Pin/html/group__PIN__SYSCALL__API.html
 */
#warning "Smudge does not currently support context switches within Windows syscalls. See lib/smudge-pin.cc for more information."
#endif

std::map<UINT32, UINT64> tid_to_syscall_nr;
std::map<UINT32, UINT64> tid_to_mem_addr;


static std::string
ins_op_to_str(smudge_ins_op_t *op)
{
  std::string ret = "";

  if(op->type      == SMUDGE_INS_OP_TYPE_IMM) ret += "imm ";
  else if(op->type == SMUDGE_INS_OP_TYPE_REG) ret += "reg ";
  else if(op->type == SMUDGE_INS_OP_TYPE_MEM) ret += "mem ";

  ret += ('0' + (char)op->idx);

  if(op->implicit) ret += " (implicit)";

  return ret;
}


static void
verbose(char const *fmt, ...)
{
  va_list args;

  if(smudge_verbose) {
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
  }
}


void
smudge_set_verbose(bool _verbose)
{
  smudge_verbose = _verbose;
}


int
smudge_init(int argc, char *argv[])
{
  return smudge_init(argc, argv, false);
}


int
smudge_init(int argc, char *argv[], bool _verbose)
{
  smudge_verbose = _verbose;

  if(shadow_mem_init() < 0) goto error;
  if(shadow_cpu_init() < 0) goto error;

  TRACE_AddInstrumentFunction(trace_insert_taint_propagation_hooks, NULL);

  return 0;

error:
  return -1;
}


void
smudge_fini()
{
  ins_hook_params_t *ins_params;
  syscall_hook_params_t *syscall_entry_params, *syscall_exit_params;

  while(ins_hook_params.size() > 0) {
    ins_params = ins_hook_params.back();
    free(ins_params);
    ins_hook_params.pop_back();
  }

  while(syscall_entry_hook_params.size() > 0) {
    syscall_entry_params = syscall_entry_hook_params.back();
    free(syscall_entry_params);
    syscall_entry_hook_params.pop_back();
  }

  while(syscall_exit_hook_params.size() > 0) {
    syscall_exit_params = syscall_exit_hook_params.back();
    free(syscall_exit_params);
    syscall_exit_hook_params.pop_back();
  }
}


smudge_ins_op_list_t*
smudge_alloc_ins_operand_list(unsigned len)
{
  unsigned i;
  smudge_ins_op_list_t *ops;

  ops = (smudge_ins_op_list_t*)malloc(sizeof(smudge_ins_op_list_t));
  for(i = 0; i < len; i++) {
    ops->push_back(smudge_ins_op_t());
  }

  return ops;
}


smudge_syscall_op_list_t*
smudge_alloc_syscall_operand_list(unsigned len)
{
  unsigned i;
  smudge_syscall_op_list_t *ops;

  ops = (smudge_syscall_op_list_t*)malloc(sizeof(smudge_syscall_op_list_t));
  for(i = 0; i < len; i++) {
    ops->push_back(smudge_syscall_op_t());
  }

  return ops;
}


void
smudge_set_ins_operand(smudge_ins_op_list_t *ops, unsigned n, 
                       smudge_ins_op_type_t type, unsigned idx, bool implicit)
{
  ops->at(n).type     = type;
  ops->at(n).idx      = idx;
  ops->at(n).implicit = implicit;
}


void
smudge_set_syscall_operand(smudge_syscall_op_list_t *ops, unsigned n, unsigned idx)
{
  ops->at(n).idx = idx;
}


uint64_t
smudge_get_cached_mem_addr(uint64_t thread_id)
{
  return tid_to_mem_addr[thread_id];
}


static void
cache_memoryop_ea(UINT64 tid, UINT64 addr)
{
  tid_to_mem_addr[tid] = addr;
}


static void
trace_insert_ins_hook(TRACE trace, VOID *arg)
{
  bool valid;
  size_t i, j, k;
  unsigned n;
  BBL bbl;
  INS ins;
  xed_iclass_enum_t ins_id;
  ins_hook_params_t *params;
  smudge_ins_op_type_t op_type;
  bool implicit;
  IPOINT ipoint;
  IARGLIST iargs;

  for(bbl = TRACE_BblHead(trace); BBL_Valid(bbl); bbl = BBL_Next(bbl)) {
    for(ins = BBL_InsHead(bbl); INS_Valid(ins); ins = INS_Next(ins)) {

      for(i = 0; i < ins_hook_params.size(); i++) {
        params = ins_hook_params[i];
        assert(params);

        ins_id = (xed_iclass_enum_t)INS_Opcode(ins);
  
        if(ins_id != params->ins_id) {
          continue;
        }

        if(INS_OperandCount(ins) < params->ops->size()) {
          continue;
        }

        verbose("0x%lx: Hooking instruction '%s'\n", INS_Address(ins), INS_Disassemble(ins).c_str());

        valid = true;
        for(j = 0; j < params->ops->size(); j++) {
          op_type  = params->ops->at(j).type;
          implicit = params->ops->at(j).implicit;
          verbose("Locating operand '%s'... ", ins_op_to_str(&params->ops->at(j)).c_str());

          n = 0;
          for(k = 0; k < INS_OperandCount(ins); k++) {
            if( implicit && !INS_OperandIsImplicit(ins, k)) continue;
            if(!implicit &&  INS_OperandIsImplicit(ins, k)) continue;

            if(op_type == SMUDGE_INS_OP_TYPE_IMM && INS_OperandIsImmediate(ins, k))   n++;
            else if(op_type == SMUDGE_INS_OP_TYPE_REG && INS_OperandIsReg(ins, k))    n++;
            else if(op_type == SMUDGE_INS_OP_TYPE_MEM && INS_OperandIsMemory(ins, k)) n++;

            if((params->ops->at(j).idx+1) == n) {
              params->ops->at(j).pin_idx = (unsigned)k;
              /* Some Pin operations, such as IARG_MEMORYOP_EA, expect the index
               * to exclude operands of other types. The normalized index adjusts
               * for this. */
              if(op_type == SMUDGE_INS_OP_TYPE_MEM) {
                params->ops->at(j).pin_idx_normalized = n-1;
              } else {
                params->ops->at(j).pin_idx_normalized = params->ops->at(j).pin_idx;
              }

              verbose("Found at index '%u' (normalized index '%u')\n",
                      params->ops->at(j).pin_idx, params->ops->at(j).pin_idx_normalized);
              break;
            }
          }
          if(k == INS_OperandCount(ins)) {
            valid = false;
            verbose("Not found\n");
            break;
          }
        }

        if(!valid) continue;
 
        switch(params->when) {
        case SMUDGE_HOOK_INS_PRE:
          ipoint = IPOINT_BEFORE;
          break;
        case SMUDGE_HOOK_INS_FALLTHROUGH:
          ipoint = IPOINT_AFTER;
          break;
        case SMUDGE_HOOK_INS_TAKEN_BRANCH:
          ipoint = IPOINT_TAKEN_BRANCH;
          break;
        default:
          assert(0);
        }
  
        iargs = IARGLIST_Alloc();

        for(j = 0; j < params->ops->size(); j++) {
          k       = params->ops->at(j).pin_idx;
          op_type = params->ops->at(j).type;

          if(op_type == SMUDGE_INS_OP_TYPE_IMM) {
            IARGLIST_AddArguments(iargs, IARG_UINT64, INS_OperandImmediate(ins, k), IARG_END);
          } else if(op_type == SMUDGE_INS_OP_TYPE_REG) {
            IARGLIST_AddArguments(iargs, IARG_UINT32, INS_Reg(ins, k), IARG_END);
          } else if(op_type == SMUDGE_INS_OP_TYPE_MEM) {
             if(ipoint == IPOINT_BEFORE) {
              IARGLIST_AddArguments(iargs, IARG_MEMORYOP_EA, params->ops->at(j).pin_idx_normalized, IARG_END);
            } else {
              /* IARG_MEMORYOP_EA is only valid at IPOINT_BEFORE, so if we are
               * using a different IPOINT we insert two analysis calls. The
               * first runs at IPOINT_BEFORE and caches the address. The second
               * runs at the given IPOINT and calls the function specified in 
               * params, which can then retrieve the cached address.
               */
              IARGLIST_AddArguments(iargs, IARG_ADDRINT, 0, IARG_END);
 
              INS_InsertPredicatedCall(ins, IPOINT_BEFORE, AFUNPTR(cache_memoryop_ea),
                                       IARG_CALL_ORDER, CALL_ORDER_DEFAULT, 
                                       IARG_UINT32, PIN_ThreadId(),
                                       IARG_MEMORYOP_EA, params->ops->at(j).pin_idx_normalized, IARG_END);
            }
          }
        }
  
        INS_InsertPredicatedCall(ins, ipoint, AFUNPTR(params->callback), 
                                 IARG_CALL_ORDER, CALL_ORDER_LAST, 
                                 IARG_ADDRINT, INS_Address(ins), 
                                 IARG_UINT32, PIN_ThreadId(), 
                                 IARG_IARGLIST, iargs, IARG_END);
  
        IARGLIST_Free(iargs);
      }
    }
  }
}


static void
syscall_entry_hook(THREADID thread_id, CONTEXT *ctxt, SYSCALL_STANDARD std, VOID *v)
{
  size_t i;
  syscall_hook_params_t *params;

  tid_to_syscall_nr[thread_id] = PIN_GetSyscallNumber(ctxt, std);

  for(i = 0; i < syscall_entry_hook_params.size(); i++) {
    params = syscall_entry_hook_params[i];
    assert(params);

    if(params->syscall_id != tid_to_syscall_nr[thread_id]) {
      continue;
    }

    if(params->ops == NULL || params->ops->size() == 0) {
      void (*callback)(UINT32, UINT64) = (void (*)(UINT32, UINT64))params->callback;
      callback(thread_id, tid_to_syscall_nr[thread_id]);
      return;
    }

    switch(params->ops->size()) {
    case 1:
      {
        void (*callback)(UINT32, UINT64, ADDRINT) 
          = (void (*)(UINT32, UINT64, ADDRINT))params->callback;
        callback(thread_id, tid_to_syscall_nr[thread_id], 
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(0).idx));
      }
      break;
    case 2:
      {
        void (*callback)(UINT32, UINT64, ADDRINT, ADDRINT) 
          = (void (*)(UINT32, UINT64, ADDRINT, ADDRINT))params->callback;
        callback(thread_id, tid_to_syscall_nr[thread_id], 
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(0).idx),
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(1).idx));
      }
      break;
    case 3:
      {
        void (*callback)(UINT32, UINT64, ADDRINT, ADDRINT, ADDRINT) 
          = (void (*)(UINT32, UINT64, ADDRINT, ADDRINT, ADDRINT))params->callback;
        callback(thread_id, tid_to_syscall_nr[thread_id], 
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(0).idx),
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(1).idx),
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(2).idx));
      }
      break;
    case 4:
      {
        void (*callback)(UINT32, UINT64, ADDRINT, ADDRINT, ADDRINT, ADDRINT) 
          = (void (*)(UINT32, UINT64, ADDRINT, ADDRINT, ADDRINT, ADDRINT))params->callback;
        callback(thread_id, tid_to_syscall_nr[thread_id], 
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(0).idx),
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(1).idx),
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(2).idx),
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(3).idx));
      }
      break;
    case 5:
      {
        void (*callback)(UINT32, UINT64, ADDRINT, ADDRINT, ADDRINT, ADDRINT, ADDRINT) 
          = (void (*)(UINT32, UINT64, ADDRINT, ADDRINT, ADDRINT, ADDRINT, ADDRINT))params->callback;
        callback(thread_id, tid_to_syscall_nr[thread_id], 
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(0).idx),
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(1).idx),
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(2).idx),
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(3).idx),
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(4).idx));
      }
      break;
    case 6:
      {
        void (*callback)(UINT32, UINT64, ADDRINT, ADDRINT, ADDRINT, ADDRINT, ADDRINT, ADDRINT) 
          = (void (*)(UINT32, UINT64, ADDRINT, ADDRINT, ADDRINT, ADDRINT, ADDRINT, ADDRINT))params->callback;
        callback(thread_id, tid_to_syscall_nr[thread_id], 
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(0).idx),
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(1).idx),
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(2).idx),
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(3).idx),
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(4).idx),
                 PIN_GetSyscallArgument(ctxt, std, params->ops->at(5).idx));
      }
      break;
    default:
      fprintf(stderr, "Syscall callback error: maximum number of arguments exceeded\n");
      break;
    }
  }
}


static void
syscall_exit_hook(THREADID thread_id, CONTEXT *ctxt, SYSCALL_STANDARD std, VOID *v)
{
  size_t i;
  syscall_hook_params_t *params;
  void (*callback)(UINT32, UINT64, ADDRINT);

  for(i = 0; i < syscall_exit_hook_params.size(); i++) {
    params = syscall_exit_hook_params[i];
    assert(params);

    if(params->syscall_id != tid_to_syscall_nr[thread_id]) {
      continue;
    }

    callback = (void (*)(UINT32, UINT64, ADDRINT))params->callback;
    callback(thread_id, tid_to_syscall_nr[thread_id], PIN_GetSyscallReturn(ctxt, std));
  }
}


int
smudge_hook_ins(ins_id_t ins_id, hook_time_t when, smudge_ins_op_list_t *ops, void *callback)
{
  /*
   * XXX NOTE: casting a function pointer (i.e. callback) to void* is safe on POSIX
   * systems, but not guaranteed by the C/C++ standards.
   */

  ins_hook_params_t *params;

  params = (ins_hook_params_t*)malloc(sizeof(ins_hook_params_t));
  if(!params) {
    return -1;
  }

  params->ins_id   = ins_id;
  params->when     = when;
  params->ops      = ops;
  params->callback = callback;

  ins_hook_params.push_back(params);

  if(!ins_hooks_enabled) {
    TRACE_AddInstrumentFunction(trace_insert_ins_hook, NULL);
    ins_hooks_enabled = true;
  }

  return 0;
}


int
smudge_unhook_ins(ins_id_t ins_id, hook_time_t when)
{
  /* Not implemented; unhooking instructions not supported on Pin. */

  return 0;
}


int
smudge_hook_syscall(syscall_id_t syscall_nr, hook_time_t when, smudge_syscall_op_list_t *ops, void *callback)
{
  syscall_hook_params_t *params;

  params = (syscall_hook_params_t*)malloc(sizeof(syscall_hook_params_t));
  if(!params) {
    return -1;
  }

  params->syscall_id = syscall_nr;
  params->when       = when;
  params->ops        = ops;
  params->callback   = callback;

  if(params->when == SMUDGE_HOOK_SYSCALL_ENTRY) {
    syscall_entry_hook_params.push_back(params);
  } else if(params->when == SMUDGE_HOOK_SYSCALL_EXIT) {
    syscall_exit_hook_params.push_back(params);
  } else {
    fprintf(stderr, "Invalid hook time for syscall %lu\n", syscall_nr);
    return -1;
  }

  /* Syscall entry hooks are enabled unconditionally, because they're needed
   * to save the syscall number for the syscall exit hooks */
  if(!syscall_entry_hooks_enabled) {
    PIN_AddSyscallEntryFunction(syscall_entry_hook, NULL);
    syscall_entry_hooks_enabled = true;
  }

  if(params->when == SMUDGE_HOOK_SYSCALL_EXIT && !syscall_exit_hooks_enabled) {
    PIN_AddSyscallExitFunction(syscall_exit_hook, NULL);
    syscall_exit_hooks_enabled = true;
  }

  return 0;
}


int
smudge_unhook_syscall(syscall_id_t syscall_nr, hook_time_t when)
{
  /* Not implemented; unhooking syscalls not supported on Pin. */

  return 0;
}


static void
trace_dump_info_ins(TRACE trace, VOID *arg)
{
  size_t i, j;
  BBL bbl;
  INS ins;
  xed_iclass_enum_t ins_id;

  for(bbl = TRACE_BblHead(trace); BBL_Valid(bbl); bbl = BBL_Next(bbl)) {
    for(ins = BBL_InsHead(bbl); INS_Valid(ins); ins = INS_Next(ins)) {

      for(i = 0; i < ins_info_ids.size(); i++) {
        ins_id = (xed_iclass_enum_t)INS_Opcode(ins);
    
        if(ins_id != ins_info_ids[i]) {
          continue;
        }
  
        fprintf(stderr, "0x%lx: %s (%u operands) ", 
                INS_Address(ins), INS_Disassemble(ins).c_str(), INS_OperandCount(ins));
        for(j = 0; j < INS_OperandCount(ins); j++) {
          fprintf(stderr, "[");
          if(INS_OperandIsImmediate(ins, j)) {
            fprintf(stderr, "i");
          }
          if(INS_OperandIsReg(ins, j)) {
            fprintf(stderr, "r(%s)", REG_StringShort(INS_OperandReg(ins, j)).c_str());
          }
          if(INS_OperandIsMemory(ins, j)) {
            fprintf(stderr, "m");
          }
          if(INS_OperandIsAddressGenerator(ins, j)) {
            fprintf(stderr, "a");
          }
          if(INS_OperandIsFixedMemop(ins ,j)) {
            fprintf(stderr, "f");
          }
          if(INS_OperandIsBranchDisplacement(ins, j)) {
            fprintf(stderr, "b");
          }
          if(INS_OperandIsImplicit(ins, j)) {
            fprintf(stderr, "x");
          }
          fprintf(stderr, "(%u)", INS_OperandWidth(ins, j));
          //fprintf(stderr, "|%u", INS_OperandNameId(ins, j));
          fprintf(stderr, "]");
        }
        fprintf(stderr, "\n");
      }
    }
  }
}


int
smudge_info_ins(ins_id_t ins_id)
{
  ins_info_ids.push_back(ins_id);

  if(!ins_info_enabled) {
    TRACE_AddInstrumentFunction(trace_dump_info_ins, NULL);
    ins_info_enabled = true;
  }

  return 0;
}

