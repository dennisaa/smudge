#include <stdio.h>
#include <stdlib.h>

#include <vector>

#include "shadow.h"
#include "smudge-pin.h"


bool               verbose      = false;
volatile bool      hooks_active = false;
std::vector<void*> free_list;


static void
print_usage(char *prog)
{
  fprintf(stderr, "Usage: %s\n", prog);
}


static void
fini(int status, void *arg)
{
  size_t i;

  fprintf(stderr, "Terminating\n");
  smudge_fini();

  for(i = 0; i < free_list.size(); i++) {
    free(free_list[i]);
  }
}


static void
push_handler_mem(uint64_t addr, uint32_t thread_id, uint64_t src_addr, uint64_t stack_addr)
{
  const color_set_t *colors;

  if(!hooks_active) return;

  fprintf(stderr, "0x%lx: push (thread_id=%u, src_addr=0x%lx, stack_addr=0x%lx)\n", 
          addr, thread_id, src_addr, stack_addr);
  fprintf(stderr, "Checking taint for address 0x%lx\n", src_addr);
  colors = shadow_mem_get_color(src_addr);
  if(colors && colors->size()) {
    fprintf(stderr, "!!! Address 0x%lx is tainted !!!\n", src_addr);
  }
}


static void
push_handler_reg(uint64_t addr, uint32_t thread_id, uint32_t src_reg, uint64_t stack_addr)
{
  const color_set_t *colors;

  if(!hooks_active) return;

  fprintf(stderr, "0x%lx: push (thread_id=%u, src_reg=%s, stack_addr=0x%lx)\n", 
          addr, thread_id, REG_StringShort((LEVEL_BASE::REG)src_reg).c_str(), stack_addr);
  fprintf(stderr, "Checking taint for register %s\n", 
          REG_StringShort((LEVEL_BASE::REG)src_reg).c_str());
  colors = shadow_cpu_get_color(src_reg, 0);
  if(colors && colors->size()) {
    fprintf(stderr, "!!! Register %s is tainted !!!\n", 
            REG_StringShort((LEVEL_BASE::REG)src_reg).c_str());
  }
}


static void
pop_handler_reg(uint64_t addr, uint32_t thread_id, uint32_t dst_reg, uint64_t stack_addr)
{
  if(!hooks_active) return;

  if(!stack_addr) stack_addr = smudge_get_cached_mem_addr(thread_id);

  fprintf(stderr, "0x%lx: pop (thread_id=%u, dst_reg=%s, stack_addr=0x%lx)\n", 
          addr, thread_id, REG_StringShort((LEVEL_BASE::REG)dst_reg).c_str(), stack_addr);
  fprintf(stderr, "Tainting register %s\n", 
          REG_StringShort((LEVEL_BASE::REG)dst_reg).c_str());
  shadow_cpu_set_color(dst_reg, 0, 8, 42);
}


static void
mov_handler_reg2reg(uint64_t addr, uint32_t thread_id, uint32_t dst_reg, uint32_t src_reg)
{
  if(!hooks_active) return;

  fprintf(stderr, "0x%lx: mov (thread_id=%u, src_reg=%s, dst_reg=%s)\n",
          addr, thread_id,  
          REG_StringShort((LEVEL_BASE::REG)src_reg).c_str(),
          REG_StringShort((LEVEL_BASE::REG)dst_reg).c_str());
}


static void
xchg_handler_reg2reg(uint64_t addr, uint32_t thread_id, uint32_t dst_reg, uint32_t src_reg)
{
  if(!hooks_active) return;

  fprintf(stderr, "0x%lx: xchg (thread_id=%u, src_reg=%s, dst_reg=%s)\n",
          addr, thread_id,  
          REG_StringShort((LEVEL_BASE::REG)src_reg).c_str(),
          REG_StringShort((LEVEL_BASE::REG)dst_reg).c_str());
}


static void
pushf_handler(uint64_t addr, uint32_t thread_id)
{
  fprintf(stderr, "Activating instruction hooks\n");
  hooks_active = true;
}


static void
popf_handler(uint64_t addr, uint32_t thread_id)
{
  fprintf(stderr, "Deactivating instruction hooks\n");
  hooks_active = false;
}


int
main(int argc, char *argv[])
{
  smudge_ins_op_list_t *ops;

  fprintf(stderr, "Smudge test (Pin)\n");

  if(PIN_Init(argc, argv)) {
    print_usage(argv[0]);
    return 1;
  }

  if(verbose) {
    fprintf(stderr, "Enabling instruction info trace\n");
    smudge_info_ins(XED_ICLASS_PUSH);
    smudge_info_ins(XED_ICLASS_POP);
    smudge_info_ins(XED_ICLASS_MOV);  // XXX: for debugging tests/simple,  can be removed
    smudge_info_ins(XED_ICLASS_XCHG); // XXX: for debugging tests/simple2, can be removed
  }

  fprintf(stderr, "Initializing Smudge\n");
  if(smudge_init(argc, argv, verbose) < 0) {
    fprintf(stderr, "Failed to initialize libsmudge\n");
    return 1;
  }

  fprintf(stderr, "Inserting instruction hooks\n");

  ops = smudge_alloc_ins_operand_list(2);
  free_list.push_back(ops);
  smudge_set_ins_operand(ops, 0, SMUDGE_INS_OP_TYPE_MEM, 0, false);
  smudge_set_ins_operand(ops, 1, SMUDGE_INS_OP_TYPE_MEM, 0, true);

  if(smudge_hook_ins(XED_ICLASS_PUSH, SMUDGE_HOOK_INS_PRE, ops, (void*)push_handler_mem) < 0) {
    fprintf(stderr, "Failed to hook 'push m8r8s8' instruction\n");
    return 1;
  }

  ops = smudge_alloc_ins_operand_list(2);
  free_list.push_back(ops);
  smudge_set_ins_operand(ops, 0, SMUDGE_INS_OP_TYPE_REG, 0, false);
  smudge_set_ins_operand(ops, 1, SMUDGE_INS_OP_TYPE_MEM, 0, true);

  if(smudge_hook_ins(XED_ICLASS_PUSH, SMUDGE_HOOK_INS_PRE, ops, (void*)push_handler_reg) < 0) {
    fprintf(stderr, "Failed to hook 'push r8r8s8' instruction\n");
    return 1;
  }

  ops = smudge_alloc_ins_operand_list(2);
  free_list.push_back(ops);
  smudge_set_ins_operand(ops, 0, SMUDGE_INS_OP_TYPE_REG, 0, false);
  smudge_set_ins_operand(ops, 1, SMUDGE_INS_OP_TYPE_MEM, 0, true);

  if(smudge_hook_ins(XED_ICLASS_POP, SMUDGE_HOOK_INS_FALLTHROUGH, ops, (void*)pop_handler_reg) < 0) {
    fprintf(stderr, "Failed to hook 'pop r8' instruction\n");
    return 1;
  }

  ops = smudge_alloc_ins_operand_list(2);
  free_list.push_back(ops);
  smudge_set_ins_operand(ops, 0, SMUDGE_INS_OP_TYPE_REG, 0, false);
  smudge_set_ins_operand(ops, 1, SMUDGE_INS_OP_TYPE_REG, 1, false);

  if(smudge_hook_ins(XED_ICLASS_MOV, SMUDGE_HOOK_INS_PRE, ops, (void*)mov_handler_reg2reg) < 0) {
    fprintf(stderr, "Failed to hook 'mov r8r8' instruction\n");
    return 1;
  }

  ops = smudge_alloc_ins_operand_list(2);
  free_list.push_back(ops);
  smudge_set_ins_operand(ops, 0, SMUDGE_INS_OP_TYPE_REG, 0, false);
  smudge_set_ins_operand(ops, 1, SMUDGE_INS_OP_TYPE_REG, 1, false);

  if(smudge_hook_ins(XED_ICLASS_XCHG, SMUDGE_HOOK_INS_PRE, ops, (void*)xchg_handler_reg2reg) < 0) {
    fprintf(stderr, "Failed to hook 'xchg r8r8' instruction\n");
    return 1;
  }


  ops = smudge_alloc_ins_operand_list(0);
  free_list.push_back(ops);

  if(smudge_hook_ins(XED_ICLASS_PUSHFQ, SMUDGE_HOOK_INS_PRE, ops, (void*)pushf_handler) < 0) {
    fprintf(stderr, "Failed to hook 'pushfq' instruction\n");
    return 1;
  }

  ops = smudge_alloc_ins_operand_list(0);
  free_list.push_back(ops);

  if(smudge_hook_ins(XED_ICLASS_POPFQ, SMUDGE_HOOK_INS_PRE, ops, (void*)popf_handler) < 0) {
    fprintf(stderr, "Failed to hook 'popfq' instruction\n");
    return 1;
  }

  PIN_AddFiniFunction(fini, NULL);

  fprintf(stderr, "Starting program\n");
  PIN_StartProgram();

  return 0;
}

