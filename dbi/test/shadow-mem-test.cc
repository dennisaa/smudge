#include <stdio.h>

#include "test.h"
#include "shadow.h"


#define NTESTS 100000000UL


void
report_shadow_stats(const shadow_stats_t *stats)
{
  print_small_banner("Shadow memory stats");
  printf("Shadow cache hits   : %llu\n", stats->shadow_cache_hits);
  printf("Shadow cache misses : %llu\n", stats->shadow_cache_misses);
  printf("Merge cache hits    : %llu\n", stats->merge_cache_hits);
  printf("Merge cache misses  : %llu\n", stats->merge_cache_misses);
  printf("Stash accesses      : %llu\n", stats->stash_accesses);
  printf("\n");
}


int
main(int argc, char *argv[])
{
  print_banner("SHADOW MEMORY UNIT TESTS");

  run_test("Shadow memory initialization",
    []() {
      return shadow_mem_init() != 0 || shadow_cpu_init() != 0;
    }
  );
  report_memory_usage();

  printf("\n");

  run_test("Color assignment (constant address, single color, size 1)",
    []() {
      for(unsigned long i = 0; i < NTESTS; i++) {
        shadow_mem_set_color(0x1234, 1, 1);
      }
      return 0;
    }
  );

  run_test("Color recovery (constant address, single color, size 1)",
    []() {
      const color_set_t *c = shadow_mem_get_color(0x1234);
      if(!c || !color_set_contains(c, 1) || get_color_set_size(c) != 1) return 1;
      return 0;
    }
  );

  run_test("Color assignment (sequential address, single color, size 1)",
    []() {
      for(unsigned long i = 0; i < NTESTS; i++) {
        shadow_mem_set_color(i+1, 1, (i%1000)+1);
      }
      return 0;
    }
  );

  run_test("Color recovery (sequential address, single color, size 1)",
    []() {
      for(unsigned long i = 0; i < NTESTS; i++) {
        const color_set_t *c = shadow_mem_get_color(i+1);
        if(!c || !color_set_contains(c, (i%1000)+1) || get_color_set_size(c) != 1) return 1;
      }
      return 0;
    }
  );

  run_test("Color assignment (sequential address, single color, size 64)",
    []() {
      for(unsigned long i = 0; i < 64*(NTESTS/64); i += 64) {
        shadow_mem_set_color(i+1, 64, 1);
      }
      return 0;
    }
  );

  run_test("Color recovery (sequential address, single color, size 64)",
    []() {
      for(unsigned long i = 0; i < 64*(NTESTS/64); i += 64) {
        std::vector<const color_set_t*> c = shadow_mem_get_color(i+1, 64);
        for(unsigned j = 0; j < 64; j++) {
          if(!c[j] || !color_set_contains(c[j], 1) || get_color_set_size(c[j]) != 1) return 1;
        }
      }
      return 0;
    }
  );

  run_test("Color assignment (constant address, single color (preallocated, stash bypass), size 1)",
    []() {
      shadow_mem_set_color(0x1234, 1, 1);
      const color_set_t *c = shadow_mem_get_color(0x1234);
      for(unsigned long i = 0; i < NTESTS; i++) {
        __shadow_mem_set_color(0x5678, 1, c);
      }
      return 0;
    }
  );

  run_test("Color recovery (constant address, single color, size 1)",
    []() {
      const color_set_t *c = shadow_mem_get_color(0x5678);
      if(!c || !color_set_contains(c, 1) || get_color_set_size(c) != 1) return 1;
      return 0;
    }
  );

  run_test("Color merge (sequential address, two colors, size 64)",
    []() {
      const color_set_t c = get_color_set(1);
      const color_set_t d = get_color_set(2);
      shadow_mem_set_color(1, 1, &c);
      shadow_mem_set_color(2, 1, &d);
      const color_set_t *c_stashed = shadow_mem_get_color(1);
      const color_set_t *d_stashed = shadow_mem_get_color(2);
      for(unsigned long i = 0; i < 64*(NTESTS/64); i += 64) {
        __shadow_mem_set_color(i+1, 64, c_stashed);
        __shadow_mem_set_color(i+1+NTESTS, 64, d_stashed);
      }
      for(unsigned long i = 0; i < 64*(NTESTS/64); i += 64) {
        shadow_mem_merge_color(i+1, i+1+NTESTS, 64);
      }
      return 0;
    }
  );

  run_test("Color recovery (sequential address, two colors, size 64)",
    []() {
      for(unsigned long i = 0; i < 64*(NTESTS/64); i += 64) {
        std::vector<const color_set_t*> c = shadow_mem_get_color(i+1, 64);
        for(unsigned j = 0; j < 64; j++) {
          if(!c[j] 
             || !color_set_contains(c[j], 1) 
             || !color_set_contains(c[j], 2)
             || get_color_set_size(c[j]) != 2) return 1;
        }
      }
      return 0;
    }
  );

  run_test("Color merge (sequential address, two colors (pre-merged, stash bypass), size 64)",
    []() {
      const color_set_t c = get_color_set(1);
      const color_set_t d = get_color_set(2);
      const color_set_t merged = merge_color_sets(&c, &d);
      shadow_mem_set_color(1, 1, &merged);
      const color_set_t *stashed = shadow_mem_get_color(1);
      for(unsigned long i = 0; i < 64*(NTESTS/64); i += 64) {
        __shadow_mem_set_color(i+1, 64, stashed);
      }
      return 0;
    }
  );

  run_test("Color recovery (sequential address, two colors, size 64)",
    []() {
      for(unsigned long i = 0; i < 64*(NTESTS/64); i += 64) {
        std::vector<const color_set_t*> c = shadow_mem_get_color(i+1, 64);
        for(unsigned j = 0; j < 64; j++) {
          if(!c[j] 
             || !color_set_contains(c[j], 1) 
             || !color_set_contains(c[j], 2)
             || get_color_set_size(c[j]) != 2) return 1;
        }
      }
      return 0;
    }
  );

  report_memory_usage();
  printf("\n");

  run_test("Shadow memory cleanup",
    []() {
      shadow_mem_fini();
      shadow_cpu_fini();
      return 0;
    }
  );
  report_memory_usage();

  printf("\n");
  printf("All tests completed\n");

  report_shadow_stats(get_shadow_stats());

  return 0;
}

