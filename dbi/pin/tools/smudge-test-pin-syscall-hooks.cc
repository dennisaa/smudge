#include <stdio.h>
#include <stdlib.h>

#include <map>
#include <vector>

#include "shadow.h"
#include "smudge-pin.h"


bool verbose = false;
std::vector<void*> free_list;
std::map<uint64_t, uint64_t> tid2buf;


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
syscall_handler_recvfrom_entry(uint32_t thread_id, uint64_t syscall_id, uint64_t buf_addr)
{

  fprintf(stderr, "entry: recvfrom (thread_id=%u, syscall_id=%lu, buf_addr=0x%jx)\n",
          thread_id, syscall_id, buf_addr);
  tid2buf[thread_id] = buf_addr;
}


static void
syscall_handler_recvfrom_exit(uint32_t thread_id, uint64_t syscall_id, uint64_t ret)
{
  uint64_t buf_addr;

  buf_addr = tid2buf[thread_id];

  fprintf(stderr, "exit: recvfrom (thread_id=%u, syscall_id=%lu, ",
          thread_id, syscall_id);
  if(ret > 0) {
    fprintf(stderr, "ret=0x%lx, ", ret);
  } else {
    fprintf(stderr, "ret=%ld, ", (INT64)ret);
  }
  fprintf(stderr, "buf=0x%jx)\n", buf_addr);

  fprintf(stderr, "Tainting %lu bytes @ addr 0x%jx\n", ret, buf_addr);
  shadow_mem_set_color(buf_addr, ret, 42);
}


int
main(int argc, char *argv[])
{
  smudge_syscall_op_list_t *ops;

  fprintf(stderr, "Smudge test (Pin)\n");

  if(PIN_Init(argc, argv)) {
    print_usage(argv[0]);
    return 1;
  }

  fprintf(stderr, "Initializing Smudge\n");
  if(smudge_init(argc, argv, verbose) < 0) {
    fprintf(stderr, "Failed to initialize libsmudge\n");
    return 1;
  }

  fprintf(stderr, "Inserting syscall hooks\n");

  ops = smudge_alloc_syscall_operand_list(1);
  free_list.push_back(ops);
  smudge_set_syscall_operand(ops, 0, 1);

  if(smudge_hook_syscall(45, SMUDGE_HOOK_SYSCALL_ENTRY, ops, (void*)syscall_handler_recvfrom_entry) < 0) {
    fprintf(stderr, "Failed to hook recvfrom syscall entry\n");
    return 1;
  }

  if(smudge_hook_syscall(45, SMUDGE_HOOK_SYSCALL_EXIT, NULL, (void*)syscall_handler_recvfrom_exit) < 0) {
    fprintf(stderr, "Failed to hook recvfrom syscall exit\n");
    return 1;
  }

  PIN_AddFiniFunction(fini, NULL);

  fprintf(stderr, "Starting program\n");
  PIN_StartProgram();

  return 0;
}

