#ifndef SMUDGE_UTIL_H
#define SMUDGE_UTIL_H

#include <stdint.h>

#include <vector>
#include <string>

uint64_t rand64();
uint64_t fast_rand64();
uint64_t fast_rand64_seq(unsigned round);

#endif /* SMUDGE_UTIL_H */

