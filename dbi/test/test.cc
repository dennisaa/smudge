#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "test.h"


void
fail()
{
  printf("Failed\n");
  exit(1);
}


void
ok()
{
  printf("OK\n");
}


void
print_banner(const char *msg)
{
  unsigned i, padding;

  padding = strlen(msg) > 69 ? 0 : 69 - strlen(msg);

  printf("\n");
  printf("*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*\n");
  printf("*");
  for(i = 0; i < padding/2; i++) printf(" ");
  printf("%s", msg);
  for(i = i + strlen(msg); i < 69; i++) printf(" ");
  printf("*\n");
  printf("*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*\n");
  printf("\n");
}


void
print_small_banner(const char *msg)
{
  unsigned i, padding;

  padding = strlen(msg) > 55 ? 0 : 55 - strlen(msg);

  printf("\n");
  printf("*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*\n");
  printf("*");
  for(i = 0; i < padding/2; i++) printf(" ");
  printf("%s", msg);
  for(i = i + strlen(msg); i < 55; i++) printf(" ");
  printf("*\n");
  printf("*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*\n");
}


void
start_timer(profile_timer_t *t)
{
  gettimeofday(&t->start, NULL);
}


void
print_elapsed_time(profile_timer_t *t, const char *prefix)
{
  gettimeofday(&t->end, NULL);
  t->diff = (t->end.tv_sec - t->start.tv_sec) + (t->end.tv_usec - t->start.tv_usec)/1000000.0;
  printf("%s%s%.3f%s", prefix, prefix ? ": " : "", t->diff, prefix ? "\n" : "");
}


long
get_virtual_memory_usage()
{
  long n;
  const char *p;
  char line[256];
  FILE *file;

  file = fopen("/proc/self/status", "r");
  if(!file) {
    return -1;
  }

  n = -1;
  while(fgets(line, 256, file) != NULL) {
    if(strncmp(line, "VmSize:", 7) == 0) {
      n = strlen(line);
      p = line;
      while (*p < '0' || *p > '9') p++;
      line[n-3] = '\0';
      n = atoi(p);
      break;
    }
  }

  fclose(file);

  return n;
}


long
get_physical_memory_usage()
{
  long n;
  const char *p;
  char line[256];
  FILE *file;

  file = fopen("/proc/self/status", "r");
  if(!file) {
    return -1;
  }

  n = -1;
  while(fgets(line, 256, file) != NULL) {
    if(strncmp(line, "VmRSS:", 6) == 0) {
      n = strlen(line);
      p = line;
      while (*p < '0' || *p > '9') p++;
      line[n-3] = '\0';
      n = atoi(p);
      break;
    }
  }

  fclose(file);

  return n;
}


void
report_memory_usage()
{
  printf("Memory usage: %ld Virtual memory (KB), %ld Physical memory (KB)\n",
         get_virtual_memory_usage(), get_physical_memory_usage());
}

