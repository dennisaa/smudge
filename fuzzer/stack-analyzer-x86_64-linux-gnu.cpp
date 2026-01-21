#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stddef.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/reg.h>
#include <sys/user.h>
#include <sys/mman.h>
#include <sys/ptrace.h>

#include <string>

#define DEBUG 0


void
debug(char const *fmt, ...)
{
  va_list args;

  if(DEBUG) {
    va_start(args, fmt);
    vfprintf(stdout, fmt, args);
    fprintf(stdout, "\n");
    va_end(args);
  }
}


std::string
hex2bin(std::string s)
{
  size_t i;
  unsigned b;
  std::string bin;

  if(s.size() % 2) {
    return "";
  }

  bin = "";
  for(i = 0; i < s.size(); i += 2) {
    sscanf(s.substr(i, 2).c_str(), "%x", &b);
    bin += (unsigned char)b;
  }

  return bin;
}


int
put_insn(std::string insn, uintptr_t pc, int pid)
{
  size_t i;
  uintptr_t data;

  while(insn.size() % sizeof(data)) insn += 0xcc;

  for(i = 0; i < insn.size(); i += sizeof(data)) {
    memcpy(&data, insn.data()+i, sizeof(data));

    if(ptrace(PTRACE_POKETEXT, pid, (void*)(pc + i), (void*)data) < 0) {
      return -1;
    }
  }

  return 0;
}


void
sig_handler(int sig, siginfo_t *siginfo, void *context)
{
  unsigned i;
  void *aligned_addr;

  debug("sig_handler(): process %d caught signal %d", getpid(), sig);
  if(sig == SIGSEGV) {
    debug("sig_handler(): caught SIGSEGV @ %p, allocating memory", siginfo->si_addr);
    mmap(siginfo->si_addr, 4096, PROT_EXEC | PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    mmap(0,                4096, PROT_EXEC | PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    for(i = 0; i < 2; i++) {
      aligned_addr = (void*)(((uintptr_t)siginfo->si_addr & 0xfffffffffffff000) + (i*4096));
      mmap(aligned_addr, 4096, PROT_EXEC | PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    }
  }

  /* Trap back to parent process */
  asm volatile("int3");
}


void
set_gpregs(int child)
{
  /* Set registers to reasonable defaults to maximize the chance that
   * memory accesses will be able to succeed. */
  ptrace(PTRACE_POKEUSER, child, 8*RAX, (void*)4096);
  ptrace(PTRACE_POKEUSER, child, 8*RBX, (void*)4096);
  ptrace(PTRACE_POKEUSER, child, 8*RCX, (void*)4096);
  ptrace(PTRACE_POKEUSER, child, 8*RDX, (void*)4096);
  //ptrace(PTRACE_POKEUSER, child, 8*RSP, (void*)4096);
  ptrace(PTRACE_POKEUSER, child, 8*RBP, (void*)4096);
  ptrace(PTRACE_POKEUSER, child, 8*RSI, (void*)4096);
  ptrace(PTRACE_POKEUSER, child, 8*RDI, (void*)4096);
  ptrace(PTRACE_POKEUSER, child, 8*R8 , (void*)4096);
  ptrace(PTRACE_POKEUSER, child, 8*R9 , (void*)4096);
  ptrace(PTRACE_POKEUSER, child, 8*R10, (void*)4096);
  ptrace(PTRACE_POKEUSER, child, 8*R11, (void*)4096);
  ptrace(PTRACE_POKEUSER, child, 8*R12, (void*)4096);
  ptrace(PTRACE_POKEUSER, child, 8*R13, (void*)4096);
  ptrace(PTRACE_POKEUSER, child, 8*R14, (void*)4096);
  ptrace(PTRACE_POKEUSER, child, 8*R15, (void*)4096);
}


void
dump_gpregs(int child)
{
  debug("******* register dump (process %d) *******", child);
  debug("rax: 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*RAX, NULL));
  debug("rbx: 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*RBX, NULL));
  debug("rcx: 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*RCX, NULL));
  debug("rdx: 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*RDX, NULL));
  debug("rsp: 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*RSP, NULL));
  debug("rbp: 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*RBP, NULL));
  debug("rsi: 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*RSI, NULL));
  debug("rdi: 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*RDI, NULL));
  debug("r8 : 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*R8 , NULL));
  debug("r9 : 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*R9 , NULL));
  debug("r10: 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*R10, NULL));
  debug("r11: 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*R11, NULL));
  debug("r12: 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*R12, NULL));
  debug("r13: 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*R13, NULL));
  debug("r14: 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*R14, NULL));
  debug("r15: 0x%jx", ptrace(PTRACE_PEEKUSER, child, 8*R15, NULL));
  debug("******* end of register dump *******");
}


int
run_stack_analysis(std::string &insn, unsigned step, short rw, int *offset, unsigned *ntraps)
{
  int ret, status, nbreakpoints;
  pid_t child;
  uint64_t rsp, rip, rsp_new, rip_new, dr0, dr1, dr2, dr6, dr7, rw_mask;
  int64_t delta;
  struct sigaction sa;
  siginfo_t siginfo;

  child     = -1;
  delta     = 0;
  (*ntraps) = 0;

  switch(child = fork()) {
  case -1:
    debug("fork() failed");
    goto error;
  case 0:
    sigemptyset(&sa.sa_mask);
    sa.sa_sigaction = sig_handler;
    sa.sa_flags = SA_SIGINFO;
    sigaction(SIGSEGV, &sa, NULL);

    ptrace(PTRACE_TRACEME, 0, NULL, NULL);
    asm volatile(
      "int3\n"
      "int3\n"
      "int3\n"
      "int3\n"
      "int3\n"
      "int3\n"
      "int3\n"
      "int3\n"
      "int3\n"
      "int3\n"
      "int3\n"
      "int3\n"
      "int3\n"
      "int3\n"
      "int3\n"
      "int3\n"
    );
    debug("Unexpected return from child process");
    exit(1);
  default:
    /* Wait for child to hit int3 */
    waitpid(child, &status, 0);

    rsp = ptrace(PTRACE_PEEKUSER, child, 8*RSP, NULL);
    rip = ptrace(PTRACE_PEEKUSER, child, 8*RIP, NULL);
    debug("(1) rip = 0x%jx, rsp = 0x%jx", rip, rsp);

    /* Configure instruction to analyze */
    if(put_insn(insn, rip, child) < 0) {
      debug("Instruction write failed");
      goto error;
    }
    debug("Wrote target instruction @ 0x%jx in process %d", rip, child);

    set_gpregs(child);
    dump_gpregs(child);

    /* Configure hardware breakpoints at rsp, rsp+step, rsp-step */
    rw_mask = (uint64_t)rw;
    debug("rw_mask = %ju", rw_mask);
    dr7 =    1              /* Enable br0 */
          | (1       << 2)  /* Enable br1 */
          | (1       << 4)  /* Enable br2 */
          | (3       << 8)  /* L/G enable */
          | (1       << 10) /* Reserved   */
          | (rw_mask << 16) /* Br0 r/w    */
          | (2       << 18) /* Br0 len 8  */
          | (rw_mask << 20) /* Br1 r/w    */
          | (2       << 22) /* Br1 len 8  */
          | (rw_mask << 24) /* Br2 r/w    */
          | (2       << 26) /* Br2 len 8  */
          ;
    dr0 = rsp-step; dr1 = rsp; dr2 = rsp+step;
    ptrace(PTRACE_POKEUSER, child, offsetof(struct user, u_debugreg[0]), (void*)dr0);
    ptrace(PTRACE_POKEUSER, child, offsetof(struct user, u_debugreg[1]), (void*)dr1);
    ptrace(PTRACE_POKEUSER, child, offsetof(struct user, u_debugreg[2]), (void*)dr2);
    ptrace(PTRACE_POKEUSER, child, offsetof(struct user, u_debugreg[7]), (void*)dr7);

    /* The instruction may perform multiple stack accesses, so after each breakpoint
     * hit, remove that breakpoint and repeat the loop until no breakpoints are left */
    nbreakpoints = 3;
    while(nbreakpoints >= 0) {
      /* Wait for trap (hardware breakpoint hit or instruction completed without
       * triggering a hardware breakpoint) */
      debug("(1) Stepping target instruction @ 0x%jx in process %d, rsp = 0x%jx", rip, child, rsp);
      set_gpregs(child);
      ptrace(PTRACE_POKEUSER, child, 8*RIP, (void*)rip);
      ptrace(PTRACE_POKEUSER, child, 8*RSP, (void*)rsp);
      ptrace(PTRACE_SINGLESTEP, child, NULL, NULL);
      waitpid(child, &status, 0);
  
      debug("(1) process %d stopped with signal %d (%s)", 
            child, WSTOPSIG(status), strsignal(WSTOPSIG(status)));
      if(WIFSTOPPED(status) && WSTOPSIG(status) == SIGSEGV) {
        /* Let the child allocate the segfaulting page and try again */
        memset(&siginfo, 0, sizeof(siginfo));
        ptrace(PTRACE_GETSIGINFO, child, NULL, &siginfo);
        debug("process %d got SIGSEGV @ %p", child, siginfo.si_addr);
        ptrace(PTRACE_SETSIGINFO, child, NULL, &siginfo);
  
        rsp_new = ptrace(PTRACE_PEEKUSER, child, 8*RSP, NULL);
        rip_new = ptrace(PTRACE_PEEKUSER, child, 8*RIP, NULL);
        debug("(2) rip = 0x%jx, rsp = 0x%jx", rip_new, rsp_new);
  
        /* Run until end of SIGSEGV handler */
        debug("Running SIGSEGV handler in process %d", child);
        ptrace(PTRACE_CONT, child, NULL, SIGSEGV);
        waitpid(child, &status, 0);
        debug("(2) process %d stopped with signal %d (%s)",
              child, WSTOPSIG(status), strsignal(WSTOPSIG(status)));
  
        rsp_new = ptrace(PTRACE_PEEKUSER, child, 8*RSP, NULL);
        rip_new = ptrace(PTRACE_PEEKUSER, child, 8*RIP, NULL);
        debug("(3) rip = 0x%jx, rsp = 0x%jx", rip_new, rsp_new);
  
        /* Reset and single step target instruction */
        debug("(2) Stepping target instruction @ 0x%jx in process %d, rsp = 0x%jx", rip, child, rsp);
        set_gpregs(child);
        ptrace(PTRACE_POKEUSER, child, 8*RIP, (void*)rip);
        ptrace(PTRACE_POKEUSER, child, 8*RSP, (void*)rsp);
        ptrace(PTRACE_SINGLESTEP, child, NULL, NULL);
        waitpid(child, &status, 0);
  
        debug("(3) process %d stopped with signal %d (%s)",
              child, WSTOPSIG(status), strsignal(WSTOPSIG(status)));
  
        rsp_new = ptrace(PTRACE_PEEKUSER, child, 8*RSP, NULL);
        rip_new = ptrace(PTRACE_PEEKUSER, child, 8*RIP, NULL);
        debug("(4) rip = 0x%jx, rsp = 0x%jx", rip_new, rsp_new);
      }
  
      /* Find delta between rsp and trap address */
      dr6 = ptrace(PTRACE_PEEKUSER, child, offsetof(struct user, u_debugreg[6]), NULL);
      switch(dr6 & 0xf) {
      case 1:
        delta = (int64_t)dr0 - rsp;
        dr7  &= ~((uint64_t)1);
        debug("br0 hit, disabling breakpoint");
        break;
      case 2:
        delta = (int64_t)dr1 - rsp;
        dr7  &= ~((uint64_t)1 << 2);
        debug("br1 hit, disabling breakpoint");
        break;
      case 4:
        delta = (int64_t)dr2 - rsp;
        dr7  &= ~((uint64_t)1 << 4);
        debug("br2 hit, disabling breakpoint");
        break;
      default:
        debug("No traps reported in dr6: 0x%jx", dr6);
        dr6 = 0;
        break;
      }
  
      if(!dr6) break;
      else {
        (*ntraps)++;
        nbreakpoints--;
        ptrace(PTRACE_POKEUSER, child, offsetof(struct user, u_debugreg[7]), (void*)dr7);
      }
    }
  
    break;
  }

  ret = 0;
  goto done;

error:
  ret = -1;

done:
  if(child) {
    dr7 = (1 << 10);
    ptrace(PTRACE_POKEUSER, child, offsetof(struct user, u_debugreg[7]), (void*)dr7);

    kill(child, SIGKILL);
  }
  while(wait(NULL) != -1) ;

  (*offset) = (int)delta;
  return ret;
}


int
main(int argc, char *argv[])
{
  int ret, offset;
  unsigned step, write_traps, total_traps, rw;
  std::string insn;

  offset = 0;
  rw     = 0;

  if(argc < 3) {
    fprintf(stderr, "Usage: %s <insn> <step>\n", argv[0]);
    return 1;
  }

  insn = std::string(argv[1]);
  insn = hex2bin(insn);

  step = strtoul(argv[2], NULL, 0);

  debug("Running stack analysis (writes only)");
  if(run_stack_analysis(insn, step, 1, &offset, &write_traps) < 0) {
    goto error;
  }
  debug("Running stack analysis (reads and writes)");
  if(run_stack_analysis(insn, step, 3, &offset, &total_traps) < 0) {
    goto error;
  }

  debug("write_traps = %u, total_traps = %u", write_traps, total_traps);
  if(total_traps > 0) {
    if(write_traps > 0)           rw |= 0x01;
    if(total_traps > write_traps) rw |= 0x10;
  } else {
    offset = 0;
    rw     = 0;
  }

  ret = 0;
  goto done;

error:
  ret = 1;

done:
  printf("%d %s%s%s\n", offset, rw & 0x10 ? "r" : "", rw & 0x01 ? "w" : "", rw ? "" : "-");
  return ret;
}

