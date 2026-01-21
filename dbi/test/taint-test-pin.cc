#include <stdio.h>

#include <vector>

#include "test.h"
#include "shadow.h"
#include "taint.h"

enum {
  RAX = 0,
  RBX,
  RCX,
  RDX,
  RSI,
  RDI,
  RBP,
  RSP,
  RIP,
  RFLAGS
};

enum {
  RED = 1,
  GREEN,
  BLUE,
  YELLOW,
  ORANGE,
  BLACK,
  BROWN,
  PURPLE,
  MAGENTA,
  CYAN
};

/* Declare tested taint functions here, since taint.h does not expose them */
void taint_mov_r4m4(UINT32, ADDRINT);
void taint_mov_m1i1(ADDRINT, void*);
void taint_push_r8(UINT32, UINT32, ADDRINT);
void taint_pop_r8(UINT32, UINT32, ADDRINT);

int
main(int argc, char *argv[])
{
  print_banner("TAINT PROPAGATION UNIT TESTS (PIN)");

  if(shadow_mem_init() != 0 || shadow_cpu_init() != 0) {
    printf("Shadow mem init failed\n");
    return 1;
  }

  run_test("Taint propagation semantics (simple)",
    []() {
      shadow_mem_set_color(0x1234, 1, RED);
      taint_mov_r4m4(RAX, 0x1234);
      if(!color_set_contains(shadow_cpu_get_color(RAX, 0), RED)) {
        return 1;
      }
      taint_mov_m1i1(0x1234, NULL);
      /* Correct behavior is to clear color at 0x1234 */
      if(shadow_mem_get_color(0x1234) != NULL) {
        return 1;
      }
      return 0;
    }
  );

  run_test("Taint propagation semantics (stack)",
    []() {
      ADDRINT rsp_addr;
      std::vector<const color_set_t*> colors;

      shadow_cpu_set_color(RBX, 0, 8, CYAN);
      /* Simulate push rbx */
      rsp_addr = 0x1008;
      taint_push_r8(RBX, RSP, rsp_addr);
      rsp_addr -= 8;
      colors = shadow_mem_get_color(rsp_addr, 8);
      if(colors.size() != 8) return 1;
      for(auto c: colors) {
        if(get_color_set_size(c) != 1 || !color_set_contains(c, CYAN)) {
          return 1;
        }
      }
      /* Taint stack pointer, then simulate pop rcx */
      shadow_cpu_set_color(RSP, 0, 4, MAGENTA);
      shadow_cpu_set_color(RSP, 4, 4, BLUE);
      taint_pop_r8(RCX, RSP, rsp_addr);
      colors = shadow_cpu_get_color(RCX, 0, 8);
      for(auto c: colors) {
        /* Each byte of RCX should be CYAN (from the previous push), MAGENTA (from
         * the first four bytes of rsp) and BLUE (from the last four bytes of rsp) */
        if(get_color_set_size(c) != 3
           || !color_set_contains(c, CYAN)
           || !color_set_contains(c, MAGENTA)
           || !color_set_contains(c, BLUE)) {
          return 1;
        }
      }
      return 0;
    }
  );

  shadow_mem_fini();
  shadow_cpu_fini();

  printf("\n");
  printf("All tests completed\n\n");

  return 0;
}

