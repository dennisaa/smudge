#include <stdint.h>

#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "util.h"


uint64_t
rand64()
{
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<unsigned long long> dis(0, 0xffffffffffffffff);
 
  return dis(gen);
}


static uint64_t
xorshift128plus()
{
  uint64_t x, y;
  static uint64_t s[2];
  static int inited = 0;

  if(!inited) {
    s[0] = rand64();
    s[1] = rand64();
    inited = 1;
  }

  x = s[0];
  y = s[1];

  s[0] = y;
  x ^= x << 23;
  s[1] = x ^ y ^ (x >> 17) ^ (y >> 26);

  return s[1] + y;
}


uint64_t
fast_rand64()
{
  return xorshift128plus();
}


uint64_t
fast_rand64_seq(unsigned round)
{
  static uint64_t prelude[] = {
    0x0000000000000000,
    0xffffffffffffffff,
    0xffffffffffffff00,
    0xffffffffffff00ff,
    0xffffffffff00ffff,
    0xffffffff00ffffff,
    0xffffff00ffffffff,
    0xffff00ffffffffff,
    0xff00ffffffffffff,
    0x00ffffffffffffff,
//  0xffffffffffffff00,
    0xffffffffffff0000,
    0xffffffffff000000,
    0xffffffff00000000,
    0xffffff0000000000,
    0xffff000000000000,
    0xff00000000000000,
    0x00000000000000ff,
    0x000000000000ff00,
    0x0000000000ff0000,
    0x00000000ff000000,
    0x000000ff00000000,
    0x0000ff0000000000,
    0x00ff000000000000,
//  0xff00000000000000,
  };

  if(round < sizeof(prelude)/sizeof(*prelude)) {
    return prelude[round];
  } else {
    return fast_rand64();
  }
}

