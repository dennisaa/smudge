#ifndef SMUDGE_INSFUZZ_H
#define SMUDGE_INSFUZZ_H

#include <stdint.h>

#include <string>
#include <map>
#include <list>
#include <vector>
#include <set>
#include <unordered_map>

#include "arch.h"

struct state_delta_t {
  std::map<std::string, SuperReg> op2val;
};

typedef std::pair<std::string, std::string> insn_descriptor_t;
typedef std::pair<unsigned, unsigned>       bit_observation_t;
typedef std::pair<unsigned, unsigned>       gpreg_bit_t;
typedef std::pair<unsigned, gpreg_t>        gpreg_state_t;

struct copy_observation_t {
  unsigned src;
  unsigned dst;
  unsigned len;
};

/* Observations from one run of an instruction */
struct observation_t {
  std::string concrete_insn;
  state_t     state_pre;
  std::map<bit_observation_t, std::list<bit_observation_t> > obs;
  std::map<bit_observation_t, state_delta_t> state_delta;
  std::map<unsigned, std::set<std::string> > op_values;
  bool               maybe_lea;
  copy_observation_t copy_obs;
};

/* Observations and predicates for each instruction descriptor. The observations
 * list for each instruction descriptor will contain n*s observations, where n
 * is the number of concrete instructions sharing the instruction descriptor, and
 * s is the number of seeds (a.k.a rounds per instruction) */
typedef std::map<insn_descriptor_t, std::list<observation_t> > observations_map_t;
typedef std::map<insn_descriptor_t, std::set<gpreg_bit_t> >    insn_predicates_t;

/* Concrete instructions that were executed, grouped by instruction descriptor */
typedef std::map<insn_descriptor_t, std::list<std::string> > insn_history_t;

extern uintptr_t analyzer_mmap;
extern uintptr_t analyzer_munmap;

#endif /* SMUDGE_INSFUZZ_H */

