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
    "\n\tpush %%rax"
    "\n\tpop  %%rax"		// taint source: stack read taints rax
    "\n\tmov  %%rax, %%rdi"	// propagate taint to rdi
    "\n\tpush %%rdi"		// taint sink: check rdi taint status before stack write
    "\n\tpop  %%rdi"
    "\n\tpopf"			// signal taint analyzer to deactivate hooks
    : : : "rax", "rdi"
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

