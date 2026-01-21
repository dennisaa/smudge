#include <stdio.h>


void
init()
{
  fprintf(stderr, "Test init\n");
}


void
run()
{
  fprintf(stderr, "Running test\n");
  asm volatile(
    "\n\tpushf"			// signal taint analyzer to activate hooks
    "\n\tpush %%rbx"
    "\n\tpop  %%rbx"		// taint source: stack read taints rax
    "\n\txchg %%rbx, %%rcx"	// propagate taint to rcx
    "\n\txchg %%rcx, %%rdx"	// propagate taint to rdx
    "\n\txchg %%rdx, %%rsi"	// propagate taint to rsi
    "\n\txchg %%rsi, %%rdi"	// propagate taint to rdi
    "\n\tpush %%rdi"		// taint sink: check rdi taint status before stack write
    "\n\tpop  %%rdi"
    "\n\tpopf"			// signal taint analyzer to deactivate hooks
    : : : "rbx", "rcx", "rdx", "rsi", "rdi"
  );
}


void
fini()
{
  fprintf(stderr, "Test fini\n");
}


int
main(int argc, char *argv[])
{
  init();
  run();
  fini();

  return 0;
}

