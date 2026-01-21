#ifndef SMUDGE_IFACE_PTRACE
#define SMUDGE_IFACE_PTRACE

#include <stdint.h>
#include <vector>

#include "arch.h"

int ptrace_get_regs (state_t *state, int pid);
int ptrace_mmap     (memaddr_t *addr, unsigned npages, int flags, int pid);
int ptrace_get_mem  (state_t *state, std::vector<Operand> &ops, int pid, bool stack_get = false);

uintptr_t ptrace_get_pc    (int pid);
void      ptrace_set_pc    (int pid, uintptr_t pc);
void      ptrace_step_insn (int pid);
int       ptrace_init      ();
void      ptrace_fini      (int child);

#endif /* SMUDGE_IFACE_PTRACE */

