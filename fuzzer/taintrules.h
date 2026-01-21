#ifndef SMUDGE_TAINTRULES_H
#define SMUDGE_TAINTRULES_H

#include <string>
#include <map>

#include "insfuzz.h"
#include "disasm.h"

int deduce_taint_rules (observations_map_t &observations, 
                        insn_history_t &insn_history,
                        std::map<insn_descriptor_t, insn_props_t> &insn_descr2props,
                        insn_predicates_t &predicates, 
                        unsigned seeds, char granularity, std::string &log);

#endif /* SMUDGE_TAINTRULES_H */

