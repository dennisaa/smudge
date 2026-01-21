#include <sys/reg.h>
#include <sys/ptrace.h>
#include <sys/user.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <signal.h>
#include <stdint.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#include <vector>

#include "log.h"
#include "arch.h"
#include "disasm.h"
#include "insfuzz.h"
#include "iface_ptrace.h"

static int  get_sigtrap_source_pid (int status, int pid);
static bool is_kernel_sigtrap      (int status, int pid);
static void dump_trap_info         (int status, int pid);
static void clear_pending_signals  (int pid);
static void ptrace_dump_mem        (int pid, memaddr_t addr, unsigned sz);

/******************************************************************************
 *                    Architecture-dependent functions                        *
 ******************************************************************************/

#if defined(__x86_64__)

int
ptrace_get_regs(state_t *state, int pid)
{
  user_regs_struct uregs;
  user_fpregs_struct ufpregs;

  /* x86 general purpose registers */
  ptrace(PTRACE_GETREGS, pid, NULL, &uregs);

  state->gpregs[0]  = uregs.r15;
  state->gpregs[1]  = uregs.r14;
  state->gpregs[2]  = uregs.r13;
  state->gpregs[3]  = uregs.r12;
  state->gpregs[4]  = uregs.rbp;
  state->gpregs[5]  = uregs.rbx;
  state->gpregs[6]  = uregs.r11;
  state->gpregs[7]  = uregs.r10;
  state->gpregs[8]  = uregs.r9;
  state->gpregs[9]  = uregs.r8;
  state->gpregs[10] = uregs.rax;
  state->gpregs[11] = uregs.rcx;
  state->gpregs[12] = uregs.rdx;
  state->gpregs[13] = uregs.rsi;
  state->gpregs[14] = uregs.rdi;
  state->gpregs[15] = uregs.rip;
  state->gpregs[16] = uregs.cs;
  state->gpregs[17] = uregs.eflags;
  state->gpregs[18] = uregs.rsp;
  state->gpregs[19] = uregs.ss;
  state->gpregs[20] = uregs.ds;
  state->gpregs[21] = uregs.es;
  state->gpregs[22] = uregs.fs;
  state->gpregs[23] = uregs.gs;

  /* x87 FPU registers */
  ptrace(PTRACE_GETFPREGS, pid, NULL, &ufpregs);

  /* XXX: Note that ufpregs.st_space is an array of unsigned ints, not a byte array */
  memcpy(&state->fpregs[0], &ufpregs.st_space[ST0*FPREG_SIZE/sizeof(unsigned)], FPREG_SIZE);
  memcpy(&state->fpregs[1], &ufpregs.st_space[ST1*FPREG_SIZE/sizeof(unsigned)], FPREG_SIZE);
  memcpy(&state->fpregs[2], &ufpregs.st_space[ST2*FPREG_SIZE/sizeof(unsigned)], FPREG_SIZE);
  memcpy(&state->fpregs[3], &ufpregs.st_space[ST3*FPREG_SIZE/sizeof(unsigned)], FPREG_SIZE);
  memcpy(&state->fpregs[4], &ufpregs.st_space[ST4*FPREG_SIZE/sizeof(unsigned)], FPREG_SIZE);
  memcpy(&state->fpregs[5], &ufpregs.st_space[ST5*FPREG_SIZE/sizeof(unsigned)], FPREG_SIZE);
  memcpy(&state->fpregs[6], &ufpregs.st_space[ST6*FPREG_SIZE/sizeof(unsigned)], FPREG_SIZE);
  memcpy(&state->fpregs[7], &ufpregs.st_space[ST7*FPREG_SIZE/sizeof(unsigned)], FPREG_SIZE);

  /* XMM registers */
  memcpy(&state->simdregs[0],  &ufpregs.xmm_space[XMM0 *SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);
  memcpy(&state->simdregs[1],  &ufpregs.xmm_space[XMM1 *SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);
  memcpy(&state->simdregs[2],  &ufpregs.xmm_space[XMM2 *SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);
  memcpy(&state->simdregs[3],  &ufpregs.xmm_space[XMM3 *SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);
  memcpy(&state->simdregs[4],  &ufpregs.xmm_space[XMM4 *SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);
  memcpy(&state->simdregs[5],  &ufpregs.xmm_space[XMM5 *SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);
  memcpy(&state->simdregs[6],  &ufpregs.xmm_space[XMM6 *SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);
  memcpy(&state->simdregs[7],  &ufpregs.xmm_space[XMM7 *SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);
  memcpy(&state->simdregs[8],  &ufpregs.xmm_space[XMM8 *SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);
  memcpy(&state->simdregs[9],  &ufpregs.xmm_space[XMM9 *SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);
  memcpy(&state->simdregs[10], &ufpregs.xmm_space[XMM10*SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);
  memcpy(&state->simdregs[11], &ufpregs.xmm_space[XMM11*SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);
  memcpy(&state->simdregs[12], &ufpregs.xmm_space[XMM12*SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);
  memcpy(&state->simdregs[13], &ufpregs.xmm_space[XMM13*SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);
  memcpy(&state->simdregs[14], &ufpregs.xmm_space[XMM14*SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);
  memcpy(&state->simdregs[15], &ufpregs.xmm_space[XMM15*SIMDREG_SIZE/sizeof(unsigned)], SIMDREG_SIZE);

  return 0;
}


int
ptrace_mmap(memaddr_t *addr, unsigned npages, int flags, int pid)
{
  uint64_t mmap_addr, mmap_ret, 
           saved_rax, saved_rcx, saved_rdx, saved_rsi, saved_rdi, 
           saved_r11, saved_r10, saved_r9,  saved_r8;
  int64_t  pagesize, errcode;
  uintptr_t saved_pc;
  int status, wait_err, ret;

  ret = 0;

  /* Save registers clobbered by the child's mmap call. */
  saved_pc  = (uintptr_t)ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*PC_REG, NULL);
  saved_rax =  (uint64_t)ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*RAX,    NULL);
  saved_rcx =  (uint64_t)ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*RCX,    NULL);
  saved_rdx =  (uint64_t)ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*RDX,    NULL);
  saved_rsi =  (uint64_t)ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*RSI,    NULL);
  saved_rdi =  (uint64_t)ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*RDI,    NULL);
  saved_r11 =  (uint64_t)ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*R11,    NULL);
  saved_r10 =  (uint64_t)ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*R10,    NULL);
  saved_r9  =  (uint64_t)ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*R9,     NULL);
  saved_r8  =  (uint64_t)ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*R8,     NULL);

  /* Call mmap in the child process. Child runs until it hits the breakpoint
   * directly after its mmap code. 
   * XXX: Note that this might mmap a page at address zero. */
  pagesize  = getpagesize();
  mmap_addr = (*addr) & ~(pagesize-1);

  ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*RDI, (void*)mmap_addr);         /* mmap addr  argument */
  ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*RSI, (void*)(npages*pagesize)); /* mmap len   argument */
  ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*R10, (void*)((int64_t)flags));  /* mmap flags argument */
  ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*PC_REG, (void*)analyzer_mmap);

  if(verbosity_set(5)) {
    verbose(5, "\t\tptrace_mmap(): saved_pc=%p, pc=%p, mmap addr=%p, mmap_len=%p, mmap_flags=%p",
            saved_pc, ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*PC_REG, NULL),
            ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*RDI, NULL),
            ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*RSI, NULL),
            ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*R10, NULL));
  }

  errno = 0;
  ptrace(PTRACE_CONT, pid, NULL, NULL);
  wait_err = waitpid(pid, &status, 0);

  if(wait_err < 0) {
    print_err("Interrupted wait: errno=%d (%s)", errno, strerror(errno));
  } else if(get_sigtrap_source_pid(status, pid) != pid && !is_kernel_sigtrap(status, pid)) {
    print_err("Unexpected signal during mmap in process %d", pid);
  }

  /* Check mmap success and restore state. */
  mmap_ret = (uint64_t)ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*RAX, NULL);
  if((flags & MAP_FIXED) && (mmap_ret != mmap_addr)) {
    errcode = -1*(int64_t)mmap_ret;
    print_err("Failed to mmap %ju bytes at address 0x%jx, got 0x%jx/err %jd `%s` (fixed, pid %d)", 
              pagesize, mmap_addr, mmap_ret, errcode, strerror(errcode), pid);
    dump_trap_info(status, pid);
    goto error;
  } else if(!(flags & MAP_FIXED) && (mmap_ret == (uintptr_t)MAP_FAILED)) {
    print_err("Failed to mmap %ju bytes (not fixed, pid %d)", pagesize, pid);
    dump_trap_info(status, pid);
    goto error;
  }

  verbose(5, "\t\tptrace_mmap(): ret=%p", mmap_ret);

  (*addr) = mmap_ret;
  goto done;

error:
  ret = -1;

done:
  ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*PC_REG, (void*)saved_pc);
  ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*RAX,    (void*)saved_rax);
  ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*RCX,    (void*)saved_rcx);
  ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*RDX,    (void*)saved_rdx);
  ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*RSI,    (void*)saved_rsi);
  ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*RDI,    (void*)saved_rdi);
  ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*R11,    (void*)saved_r11);
  ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*R10,    (void*)saved_r10);
  ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*R9,     (void*)saved_r9);
  ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*R8,     (void*)saved_r8);

  return ret;
}

#else
  #error "Unsupported architecture"
#endif

/******************************************************************************
 *                     Architecture-neutral functions                         *
 ******************************************************************************/

static int
get_sigtrap_source_pid(int status, int pid)
{
  siginfo_t siginfo;

  memset(&siginfo, 0, sizeof(siginfo));
  ptrace(PTRACE_GETSIGINFO, pid, NULL, &siginfo);

  if(WSTOPSIG(status) != SIGTRAP) return -1;

  return siginfo.si_pid;
}


static bool
is_kernel_sigtrap(int status, int pid)
{
  siginfo_t siginfo;

  memset(&siginfo, 0, sizeof(siginfo));
  ptrace(PTRACE_GETSIGINFO, pid, NULL, &siginfo);

  return (WSTOPSIG(status) == SIGTRAP) && (siginfo.si_code == SI_KERNEL);
}


static void
dump_trap_info(int status, int pid)
{
  siginfo_t siginfo;

  memset(&siginfo, 0, sizeof(siginfo));
  ptrace(PTRACE_GETSIGINFO, pid, NULL, &siginfo);

  printf("\t\t******* process %d trapped with signal %d (%s) *******\n", 
         pid, WSTOPSIG(status), strsignal(WSTOPSIG(status)));
  /* For si_code values, see /usr/include/x86_64-linux-gnu/bits/siginfo-consts.h */
  printf("\t\tsiginfo.si_code=%d\n", siginfo.si_code);
  printf("\t\tsiginfo.si_pid=%d\n", siginfo.si_pid);
  printf("\t\tsiginfo.si_errno=%d\n", siginfo.si_errno);
  if(WSTOPSIG(status) == SIGSEGV || WSTOPSIG(status) == SIGTRAP) {
    printf("\t\tsiginfo.si_addr=%p\n", siginfo.si_addr);
    if(siginfo.si_addr) {
      printf("\t\tmem dump:\n"); 
      ptrace_dump_mem(pid, ((memaddr_t)siginfo.si_addr)-16, 48);
    }
  }
  printf("\t\t******* end of trap dump *******\n");
}


static void
clear_pending_signals(int pid)
{
  int status;

  while(waitpid(pid, &status, WNOHANG) > 0) {
    verbose(3, "Clearing pending signal for process %d (status %d)", pid, status);
    dump_trap_info(status, pid);
  }
}


static void
ptrace_dump_mem(int pid, memaddr_t addr, unsigned sz)
{
  unsigned i, j, n;
  memval_t data;

  n = sz/sizeof(memval_t);
  if(sz % sizeof(memval_t)) n += 1;

  for(i = 0; i < n; i++) {
    data = (memval_t)ptrace(PTRACE_PEEKDATA, pid, addr, NULL);

    printf("\t\t0x%016jx:", addr);
    for(j = 0; j < sizeof(memval_t); j++) {
      if(!(j % 4)) printf(" ");
      printf("%02x", ((uint8_t*)&data)[j]);
    }
    printf("\n");

    addr += sizeof(memval_t);
  }
}


int
ptrace_get_mem(state_t *state, std::vector<Operand> &ops, int pid, bool stack_get)
{
  gpreg_t sp;
  memaddr_t addr;
  int flags;

  sp = arch_get_gpreg_val(state, SP_REG);
  if(!sp) {
    print_err("Unexpected stack pointer value: 0x%jx", sp);
    return -1;
  }

  for(auto &op: ops) {
    if((op.type == Operand::OP_TYPE_TOS) && stack_get) {
      op.mem.addr = sp + op.stack_offset;
      verbose(4, "\t\tstack read @ addr=0x%jx (sp=0x%jx, offset=%hd)", 
              op.mem.addr, sp, op.stack_offset);
    } else if(op.type != Operand::OP_TYPE_MEM) {
      continue;
    }

    if(op.mem.underflow) {
      print_warn("ptrace_get_mem(): Memory fetch '%s' will likely fail due to address underflow",
                 op.to_str().c_str());
    }

    /* Try to read the value at address op.mem.addr. */
    errno = 0;
    state->mem[op.mem.addr] = (memval_t)ptrace(PTRACE_PEEKDATA, pid, op.mem.addr, NULL);
    if(stack_get && !errno) {
      state->tos = state->mem[op.mem.addr];
      verbose(4, "\t\tstack read value: 0x%jx", state->tos);
    }

    if(errno == EFAULT || errno == EIO) { /* Address not yet mapped. */
      addr  = op.mem.addr;
      flags = MAP_ANONYMOUS | MAP_FIXED | MAP_PRIVATE;
      /* XXX: allocate two pages instead of one in case the memory read fetches
       *      multiple bytes and crosses the end of the page in doing so */
      if(ptrace_mmap(&addr, 2, flags, pid) < 0) return -1;

      /* Try again to read the value at address op.mem.addr. */
      errno = 0;
      state->mem[op.mem.addr] = (memval_t)ptrace(PTRACE_PEEKDATA, pid, op.mem.addr, NULL);
      if(stack_get) {
        state->tos = state->mem[op.mem.addr];
        verbose(4, "\t\tstack read value: 0x%jx", state->tos);
      }

      if(errno == EFAULT || errno == EIO) {
        print_err("Cannot read address 0x%jx (pid %d)", op.mem.addr, pid);
        return -1;
      } else if(errno) {
        goto unexpected_error;
      }
    } else if(errno) {
      goto unexpected_error;
    }
  }

  return 0;

unexpected_error:
  print_err("ptrace_get_mem(): Unexpected error %d", errno);
  return -1;
}


uintptr_t
ptrace_get_pc(int pid)
{
  return (uintptr_t)ptrace(PTRACE_PEEKUSER, pid, USER_REG_SIZE*PC_REG, NULL);
}


void
ptrace_set_pc(int pid, uintptr_t pc)
{
  ptrace(PTRACE_POKEUSER, pid, USER_REG_SIZE*PC_REG, (void*)pc);
}


void
ptrace_step_insn(int pid)
{
  int status;

  ptrace(PTRACE_SINGLESTEP, pid, NULL, NULL);
  waitpid(pid, &status, 0);
}


int
ptrace_init()
{
  int child, status;

  verbose(2, "Initializing ptrace interface");

  child = fork();
  if(child < 0) {
    perror("Failed to start analysis process");
    return -1;
  } else if(!child) {
    ptrace(PTRACE_TRACEME, 0, NULL, NULL);

    /* Prepare FPU to support fuzzing floating point instructions */
    FPU_INIT;

    /* Start a minimal process for the parent to fuzz instructions in */
    execl("./analyzer", "./analyzer", (char*)NULL);

    exit(0);
  }

  /* Wait until child receives SIGSTOP and is ready to run instructions */
  waitpid(child, &status, 0);

  /* Configure ptrace options */
  ptrace(PTRACE_SETOPTIONS, child, NULL, (void*)PTRACE_O_TRACESYSGOOD);

  /* Run child until it hits the breakpoint where we'll write instructions */
  ptrace(PTRACE_CONT, child, NULL, NULL);
  waitpid(child, &status, 0);

  dump_trap_info(status, child);

  /* Get pointers to the analyzer's mmap and munmap functions */
  if(!analyzer_mmap || !analyzer_munmap) { 
    analyzer_mmap   = (uintptr_t)ptrace(PTRACE_PEEKUSER, child, 
                                        USER_REG_SIZE*ANALYZER_MMAP_SRC, NULL);
    analyzer_munmap = (uintptr_t)ptrace(PTRACE_PEEKUSER, child, 
                                        USER_REG_SIZE*ANALYZER_MUNMAP_SRC, NULL);
  }

  return child;
}


void
ptrace_fini(int child)
{
  if(child) kill(child, SIGKILL);
}

