#include <stdio.h>
#include <stdint.h>

#include "../arch.h"

uintptr_t analyzer_mmap   = 0;
uintptr_t analyzer_munmap = 0;

int
main(int argc, char *argv[])
{
  int i;
  uint64_t v64;
  reg512_t v512;
  SuperReg r, s;

  v64 = 0xdeadbeefdeadbeef;
  r   = v64;
  printf("r       : ");
  for(i = 8*sizeof(v64); i > 0; i--) {
    printf("%hu", r.bit(i-1));
  }
  printf("\n");

  printf("r << 3  : ");
  r <<= 3;
  for(i = 8*sizeof(v64); i > 0; i--) {
    printf("%hu", r.bit(i-1));
  }
  printf("\n");

  printf("r >> 12 : ");
  r >>= 12;
  for(i = 8*sizeof(v64); i > 0; i--) {
    printf("%hu", r.bit(i-1));
  }
  printf("\n");

  printf("r & 0xff: ");
  s = (uint64_t)0xff;
  r &= s;
  for(i = 8*sizeof(v64); i > 0; i--) {
    printf("%hu", r.bit(i-1));
  }
  printf("\n");

  return 0;
}

