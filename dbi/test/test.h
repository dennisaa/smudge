#ifndef TEST_H
#define TEST_H

#include <stdio.h>
#include <sys/time.h>

typedef struct {
  struct timeval start;
  struct timeval end;
  double         diff;
} profile_timer_t;

void fail();
void ok();

void print_banner       (const char *msg);
void print_small_banner (const char *msg);

void start_timer        (profile_timer_t *t);
void print_elapsed_time (profile_timer_t *t, const char *prefix = "");

long get_virtual_memory_usage  ();
long get_physical_memory_usage ();
void report_memory_usage       ();

template<typename F>
void run_test(const char *descr, F test_func)
{
  profile_timer_t timer;

  start_timer(&timer);
  printf("%s... ", descr);
  if(test_func()) fail();
  ok();
  print_elapsed_time(&timer, "Test completed in (s)");
}

#endif /* TEST_H */

