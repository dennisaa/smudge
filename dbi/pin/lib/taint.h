/*
 * XXX: Use ir2dbi-pin to generate taint.cc from Smudge instruction fuzzing
 *      results, then copy it here and run make to build the Pin DTA library.
 *      The generated taint.c contains the implementation of the functions
 *      declared in this header file.
 */

#ifndef SMUDGE_TAINT_H
#define SMUDGE_TAINT_H

extern bool smudge_verbose;

#ifndef UNIT_TEST
#define UNIT_TEST 0
#endif

#if UNIT_TEST
  #include <stdint.h>
  #define ADDRINT uint64_t
  #define UINT32  uint32_t
#else
  #include "pin.H"
  void trace_insert_taint_propagation_hooks (TRACE trace, void *arg);
#endif /* UNIT_TEST */

#endif /* SMUDGE_TAINT_H */

