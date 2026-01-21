#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <assert.h>

#include <string>
#include <map>
#include <set>
#include <list>
#include <vector>
#include <iterator>

#include "insfuzz.h"
#include "log.h"
#include "xstring.h"
#include "disasm.h"
#include "taintrules.h"


typedef std::pair<bit_observation_t, bit_observation_t> hypothesis_t;
typedef std::pair<bit_observation_t, unsigned> bit_range_t;

enum RuleType {
  RULE_TYPE_TAINT,
  RULE_TYPE_LEA,
  RULE_TYPE_CLEAR,
  RULE_TYPE_PREDICATE_TAINT
};

struct rule_t {
  enum RuleType                       type;
  unsigned short                      dst_index;
  copy_observation_t                  copy_obs;
  std::set<gpreg_bit_t>*              predicate_bits;
  std::pair<bit_range_t, bit_range_t> rule;
};

std::map<insn_descriptor_t, std::map<hypothesis_t, unsigned> > hypotheses;
std::map<insn_descriptor_t, std::list<rule_t> > rules;
std::list<std::string> special_case_rules;
std::map<insn_descriptor_t, std::set<std::vector<uint8_t> > > taken_predicates;
std::map<insn_descriptor_t, std::map<bool, std::set<std::set<gpreg_state_t> > > > predicate_states;

struct dependency_node_t {
  std::list<bit_range_t> ranges;
  bool equals(const dependency_node_t &rhs) { return ranges == rhs.ranges; }
  bool operator <(const dependency_node_t &rhs) const {
    if(ranges.size() != rhs.ranges.size()) return ranges.size() < rhs.ranges.size();
    auto it_lhs = ranges.begin();
    auto it_rhs = rhs.ranges.begin();
    while(it_lhs != ranges.end()) {
      if(*it_lhs < *it_rhs) return true;
      it_lhs++;
      it_rhs++;
    }
    return false;
  }
};

struct dependency_graph_t {
  std::map<dependency_node_t, std::set<dependency_node_t> > edges;
};


/******************************************************************************
 *                            Utility functions                               *
 ******************************************************************************/

static hypothesis_t
make_hypothesis(const bit_observation_t &src_bit, const bit_observation_t &dst_bit)
{
  return std::pair<bit_observation_t, bit_observation_t>(src_bit, dst_bit);
}


static bool
rule_comparator(const rule_t &r, const rule_t &s)
{
  /* Order non-taint rules before everything else */
  if(r.type != RULE_TYPE_TAINT) return true;

  /* Sort by destination range first, then source range */
  return (r.rule.second == s.rule.second)
            ? r.rule.first  < s.rule.first
            : r.rule.second < s.rule.second;
}


static bit_range_t
make_bit_range(const bit_observation_t &obs)
{
  return std::pair<bit_observation_t, unsigned>(obs, 1);
}


static std::string
gpreg_idx_to_str(unsigned idx)
{
  return std::string(gpreg_names[arch_gpreg_idx(idx)]);
}


static std::string
gpreg_bit_to_str(const gpreg_bit_t &b)
{
  char buf[64];

  sprintf(buf, "%s.%u", gpreg_names[arch_gpreg_idx(b.first)], b.second);
  return std::string(buf);
}


static unsigned
gpreg_bit_to_op_idx(const gpreg_bit_t &b, const insn_descriptor_t &insn,
                    std::map<insn_descriptor_t, insn_props_t> &insn_descr2props)
{
  unsigned i;
  std::string name;

  name = gpreg_bit_to_str(b);

  for(i = 0; i < insn_descr2props[insn].op_summary.size(); i++) {
    if((*insn_descr2props[insn].op_summary[i].name) == name.substr(0, name.rfind('.'))) return i;
  }

  return (unsigned)-1;
}

/******************************************************************************
 *                          Hypothesis derivation                             *
 ******************************************************************************/

static void
derive_hypotheses(observations_map_t &observations)
{
  hypothesis_t h;

  for(auto &kv: observations) {
    hypotheses[kv.first]; /* Ensure there's an entry for every instruction */

    for(auto &obs: kv.second) {
      for(auto &dep: obs.obs) {
        for(auto &dst_bit: dep.second) {
          h = make_hypothesis(dep.first, dst_bit);
          hypotheses[kv.first][h]++;
        }
      }
    }
  }
}


/******************************************************************************
 *                           Predicate detection                              *
 ******************************************************************************/

static int
minimize_predicate_dnfs(const insn_descriptor_t &insn, insn_predicates_t &predicates, 
                        std::set<std::vector<uint8_t> > &predicate_states)
{
  int fd;
  FILE *cmd_out;
  std::string cmd;
  char fname[18], *buf;
  size_t n, ninputs;
  ssize_t i, nread;
  uint8_t b;
  std::vector<char> implicant;
  std::vector<uint8_t> state;

  strncpy(fname, "/tmp/fileXXXXXXXX", sizeof(fname));
  fd = mkstemp(fname);
  if(fd < 0) {
    print_err("Failed to open temporary file");
    return -1;
  }

  ninputs = predicates[insn].size();

  /* Number of input/output variables in the specification */
  dprintf(fd, ".i %zu\n", ninputs);
  dprintf(fd, ".o 1\n");
  /* .type f means that Espresso should assume all unspecified variable 
   * assignments make the function false, i.e. we only provide the ON-set
   * in our specification */
  dprintf(fd, ".type f\n");

  /* List all concrete predicate states that imply the instruction is taken, 
   * one line per state */
  for(auto &bits: predicate_states) {
    for(auto b: bits) dprintf(fd, "%u ", b);
    dprintf(fd, " 1\n");
  }

  /* End of Espresso input file */
  dprintf(fd, ".e\n");

  /* Call Espresso to do the hard work of minimizing the predicates */
  cmd = std::string(ESPRESSO_PATH) + "/src/espresso " + fname;
  cmd_out = popen(cmd.c_str(), "r");
  if(!cmd_out) {
    print_err("Command failed for instruction %s %s: '%s'", 
              insn.first.c_str(), insn.second.c_str(), cmd.c_str());
    perror("popen");
    close(fd);
    unlink(fname);
    return -1;
  }

  buf   = NULL;
  n     = 0;
  errno = 0;
  predicate_states.clear();
  while((nread = getline(&buf, &n, cmd_out)) != -1) {
    if(!nread) continue;
    if(buf[0] == '.' || buf[0] == '#') continue;

    implicant.clear();
    for(i = 0; i < nread; i++) {
      if(buf[i] == ' ') break;
      implicant.push_back(buf[i]);
    }
    assert(implicant.size() == ninputs);

    state.clear();
    for(auto bit: implicant) {
      if(bit == '-') b = 2; /* 2 means don't care */
      else b = (bit == '0') ? 0 : 1;
      state.push_back(b);
    }
    predicate_states.insert(state);
  }

  free(buf);
  close(fd);
  unlink(fname);

  if(!feof(cmd_out) && errno != 0) {
    perror("Error parsing function minimization output from pipe");
    pclose(cmd_out);
    return -1;
  }

  pclose(cmd_out);

  return 0;
}


static void
save_predicate_state(const insn_descriptor_t &insn, insn_predicates_t &predicates,
                     bool taken, state_t *state)
{
  std::set<gpreg_state_t> reg_states;
  gpreg_state_t r;

  for(auto &pred: predicates[insn]) {
    r = gpreg_state_t();

    r.first  = pred.first;
    r.second = state->gpregs[arch_gpreg_idx(pred.first)];

    reg_states.insert(r);
  }

  predicate_states[insn][taken].insert(reg_states);
}


static int
find_taken_predicates(const insn_descriptor_t &insn, observations_map_t &observations, 
                      insn_predicates_t &predicates, unsigned seeds)
{
  bool conditional;
  gpreg_t reg;
  unsigned bit, val;
  std::set<std::vector<uint8_t> > predicate_states;
  std::vector<uint8_t> state;

  /* If there isn't at least one apparently conditional hypothesis for this 
   * instruction, we don't need to look for a predicate. */
  conditional = false;
  for(auto &h: hypotheses[insn]) {
    if(h.second != seeds) {
      conditional = true;
      break;
    }
  }
  if(!conditional) return 0;

  if(predicates[insn].empty()) return 0;

  /* Get concrete predicate bit states for each observation that shows 
   * a bit influence. */
  verbose(2, "Taken predicate states for %s:", insn.first.c_str());
  if(verbosity >= 2) {
    for(auto &pred: predicates[insn]) {
      verbose_noeol(2, "\t%s\t", gpreg_bit_to_str(pred).c_str());
    }
    verbose(2, "");
  }

  for(auto &obs: observations[insn]) {
    /* Skip observations where no bit influences were seen */
    if(obs.obs.empty()) {
      save_predicate_state(insn, predicates, false, &obs.state_pre);
      continue;
    }
    save_predicate_state(insn, predicates, true, &obs.state_pre);

    /* What were the conditions for this bit influence to happen? */
    state.clear();
    for(auto &pred: predicates[insn]) {
      reg = obs.state_pre.gpregs[arch_gpreg_idx(pred.first)];
      bit = pred.second;

      val = (reg & (1 << bit)) ? 1 : 0;
      state.push_back(val);
    }

    if(predicate_states.insert(state).second) {
      if(verbosity >= 2) {
        for(auto v: state) verbose_noeol(2, "\t%u\t", v);
        verbose(2, "");
      }
    }
  }

  /* Minimize the predicate formulas */
  if(minimize_predicate_dnfs(insn, predicates, predicate_states) < 0) {
    return -1;
  }

  verbose(2, "Minimized predicate states for %s:", insn.first.c_str());
  if(verbosity >= 2) {
    for(auto &pred: predicate_states) {
      for(auto v: pred) verbose_noeol(2, "\t%u\t", v);
      verbose(2, "");
    }
  }

  taken_predicates[insn] = predicate_states;

  return 0;
}


/******************************************************************************
 *                             Rule generation                                *
 ******************************************************************************/

static bool
maybe_emit_lea_rule(observations_map_t &observations, const insn_descriptor_t &insn)
{
  rule_t r;
  unsigned maybe_lea;

  maybe_lea = 0;
  for(auto &obs: observations[insn]) {
    if(obs.maybe_lea) maybe_lea++;
  }

  if((maybe_lea > 0) && (maybe_lea == observations[insn].size())) {
    r = rule_t();

    r.type = RULE_TYPE_LEA;
    r.copy_obs.src = observations[insn].begin()->copy_obs.src;
    r.copy_obs.dst = observations[insn].begin()->copy_obs.dst;
    r.copy_obs.len = observations[insn].begin()->copy_obs.len;

    rules[insn].push_back(r);

    return true;
  }

  return false;
}


static bool
maybe_emit_clear_or_predicate_taint_rules(
    std::map<unsigned, unsigned> &op_taint_count,
    const insn_descriptor_t &insn,
    std::map<insn_descriptor_t, insn_props_t> &insn_descr2props,
    insn_predicates_t &predicates)
{
  unsigned i, n;
  op_summary_t *op;
  rule_t r;

  n = 0;
  for(i = 0; i < insn_descr2props[insn].op_summary.size(); i++) {
    op = &insn_descr2props[insn].op_summary[i];
    if(!op_taint_count[i] && !op->implicit
       &&  (op->access & Operand::OP_AC_WRITE) 
       && !(op->access & Operand::OP_AC_READ)) {
      /* The operand is written but not affected by any operand's taint 
       * (including its own). This happens in cases like mov rax,1. */

      if(predicates[insn].empty()) {
        /* Unpredicated instruction, so clear taint */
        r = rule_t();
  
        r.type = RULE_TYPE_CLEAR;
        r.dst_index = i;
  
        rules[insn].push_back(r);
      } else {
        /* Predicated instruction, taint depends on predicate bits */
        r = rule_t();

        r.type = RULE_TYPE_PREDICATE_TAINT;
        r.predicate_bits = &predicates[insn];
        r.dst_index = i;

        rules[insn].push_back(r);
      }

      n++;
    }
  }

  return n > 0;
}


static void
emit_rules(observations_map_t &observations, unsigned seeds,
           std::map<insn_descriptor_t, insn_props_t> &insn_descr2props,
           insn_predicates_t &predicates)

{
  bool is_lea;
  rule_t r;
  const hypothesis_t *hypothesis;
  std::map<unsigned, unsigned> op_taint_count;

  /* kv: (insn_descriptor_t, std::map<hypothesis_t, unsigned>) */
  for(auto &kv: hypotheses) {
    is_lea = false;
    op_taint_count.clear();

    if(kv.second.empty()) {
      /* No hypotheses on operand value effects, check for lea behavior */
      is_lea = maybe_emit_lea_rule(observations, kv.first);
    } else {
      /* Emit rules that capture operand value relationships. These rules are
       * at bit granularity; that may be adjusted later during rule simplification. */
      for(auto &h: kv.second) {
        r = rule_t();
  
        hypothesis    = &h.first;
        r.type        = RULE_TYPE_TAINT;
        r.rule.first  = make_bit_range(hypothesis->first);  /* src range */
        r.rule.second = make_bit_range(hypothesis->second); /* dst range */
  
        rules[kv.first].push_back(r);

        /* Increase activation count for the destination operand index */
        op_taint_count[hypothesis->second.first]++;
      }
    }

    if(!is_lea) {
      maybe_emit_clear_or_predicate_taint_rules(op_taint_count, kv.first, 
                                                insn_descr2props, predicates);
    }
  }
}


/******************************************************************************
 *                          Special case detection                            *
 ******************************************************************************/

static void
detect_special_cases(observations_map_t &observations, 
                     std::map<insn_descriptor_t, insn_props_t> &insn_descr2props, 
                     unsigned seeds)
{
  typedef std::pair<unsigned, std::string> constant_op_val_t;
  typedef std::map<std::string, std::list<constant_op_val_t> > special_case_map_t;

  size_t i, j;
  char rule_buf[64];
  std::vector<Operand> ops;
  std::string mnem;
  const std::string *concrete_insn;
  std::list<constant_op_val_t> *const_list;
  std::map<std::string, std::map<unsigned, std::set<std::string> > > op_values;
  std::map<insn_descriptor_t, special_case_map_t> special_cases;
  std::map<std::string, insn_descriptor_t> concrete_insn_to_descr;
  std::map<std::string, observation_t*> concrete_insn_to_obs;
  std::map<std::string, unsigned> sc_hypotheses;

  for(auto &kv: observations) {
    for(auto &obs: kv.second) {
      concrete_insn_to_descr[obs.concrete_insn] = kv.first;
      concrete_insn_to_obs  [obs.concrete_insn] = &obs;

      for(i = 0; i < insn_descr2props[kv.first].op_summary.size(); i++) {
        if(insn_descr2props[kv.first].op_summary[i].implicit) continue;

        for(auto &val: obs.op_values[i]) op_values[obs.concrete_insn][i].insert(val);
      }
    }
  }

  for(auto &kv: op_values) {
    for(auto &op_val: kv.second) {
      if(op_val.second.size() == 1) {
        verbose(2, "insn %s operand %u has constant value %s", 
                kv.first.c_str(), op_val.first, op_val.second.begin()->c_str());

        special_cases[concrete_insn_to_descr[kv.first]][kv.first]
          .push_back(constant_op_val_t(op_val.first, *(op_val.second.begin())));
      }
    }
  }

  /* Generalize special cases as far as possible, for example: 
   *   - insn lea rbp, [rip + 0x20293e] operand 0 has constant value 6302273
   *       This can be generalized to 'lea <dst>, [rip + <offset>]'
   *   - insn xor eax, eax operand 0 has constant value 0
   *       This can be generalized to 'xor <op>, <op>'
   * Generalization rules:
   *   - Look for operand patterns shared between all special cases for a given insn descr;
   *     for example, all cases have a memory operand with rip as the base and a fixed offset (no other components)
   *   - Look for operand patterns /within/ a concrete insn, i.e. src and dest are the same
   *     (verify that this holds for all related special cases before drawing conclusions)
   */
  for(auto &kv: special_cases) {
    sc_hypotheses.clear();
    for(auto &sc: kv.second) {
      concrete_insn = &sc.first;
      const_list    = &sc.second;

      mnem = *concrete_insn;
      ops.clear();
      if(parse_operands_one(mnem, ops, &concrete_insn_to_obs[*concrete_insn]->state_pre, false, 0) < 0) {
        print_warn("Failed to parse instruction '%s'", concrete_insn->c_str());
        break;
      }
      mnem = split(*concrete_insn, '\t')[0];

      for(i = 0; i < ops.size(); i++) {
        for(j = i+1; j < ops.size(); j++) {

          /* Detect cases like xor eax, eax */
          if(ops[i].to_str() == ops[j].to_str()) {
            for(auto &c: *const_list) {
              snprintf(rule_buf, sizeof(rule_buf), "edge_case(%s): if %zu === %zu then clear(%u)", mnem.c_str(), i, j, c.first);
              sc_hypotheses[std::string(rule_buf)]++;
            }
          }
        }
      }
    }

    for(auto &h: sc_hypotheses) {
      /* FIXME: this will break for instructions that have multiple special cases */
      if(h.second == kv.second.size()) {
        /* TODO: emit the rule iff it matches for none of the regular cases */
        special_case_rules.push_back(h.first);
      }
    }
  }
}


/******************************************************************************
 *                            Rule simplification                             *
 ******************************************************************************/

static void
set_granularity(char granularity, 
                std::map<insn_descriptor_t, insn_props_t> &insn_descr2props)
{
  bit_range_t *src_range, *dst_range;
  bit_observation_t *src_obs, *dst_obs;

  for(auto &kv: rules) {
    for(auto &rule: kv.second) {
      if(rule.type != RULE_TYPE_TAINT) continue;

      src_range = &rule.rule.first;
      src_obs   = &src_range->first;

      dst_range = &rule.rule.second;
      dst_obs   = &dst_range->first;

      if(granularity == 'B') {
        /* Set granularity, unless this is a flags register (always keep 
         * those at bit granularity) */
        if(!insn_descr2props[kv.first].op_summary[src_obs->first].flags) {
          src_obs->second /= 8;
        }
        if(!insn_descr2props[kv.first].op_summary[dst_obs->first].flags) {
          dst_obs->second /= 8;
        }
      } else if(granularity == 'w') {
        if(!insn_descr2props[kv.first].op_summary[src_obs->first].flags) {
          src_obs->second /= 8*sizeof(gpreg_t);
        }
        if(!insn_descr2props[kv.first].op_summary[dst_obs->first].flags) {
          dst_obs->second /= 8*sizeof(gpreg_t);
        }
      }
    }
  }
}


static void
merge_duplicate_bit_ranges(std::list<rule_t> &rules,
                           std::list<rule_t>::iterator &prev_rule,
                           std::list<rule_t>::iterator &curr_rule,
                           bit_range_t *src_range_prev, bit_observation_t *src_obs_prev,
                           bit_range_t *src_range, bit_observation_t *src_obs,
                           bit_range_t *dst_range_prev, bit_observation_t *dst_obs_prev,
                           bit_range_t *dst_range, bit_observation_t *dst_obs)
{
  if((src_obs->second == src_obs_prev->second)
     && (dst_obs->second == dst_obs_prev->second)) {
    curr_rule = rules.erase(curr_rule);
  } else {
    curr_rule++;
  }
}


static void
collapse_bit_ranges(std::list<rule_t> &rules,
                    std::list<rule_t>::iterator &prev_rule,
                    std::list<rule_t>::iterator &curr_rule,
                    bit_range_t *src_range_prev, bit_observation_t *src_obs_prev,
                    bit_range_t *src_range, bit_observation_t *src_obs,
                    bit_range_t *dst_range_prev, bit_observation_t *dst_obs_prev,
                    bit_range_t *dst_range, bit_observation_t *dst_obs)
{
  /* If the current source and destination range are immediately adjacent
   * to the previous ranges, merge them. */
  if(   (src_obs->second == (src_obs_prev->second + src_range_prev->second))
     && (dst_obs->second == (dst_obs_prev->second + dst_range_prev->second))) {
    src_range_prev->second += src_range->second;
    dst_range_prev->second += dst_range->second;

    curr_rule = rules.erase(curr_rule);
  } else {
    curr_rule++;
  }
}


static void
merge_bit_ranges()
{
  std::list<rule_t>::iterator curr_rule, prev_rule;
  bit_range_t *src_range, *src_range_prev, *dst_range, *dst_range_prev;
  bit_observation_t *src_obs, *src_obs_prev, *dst_obs, *dst_obs_prev;
  void (*merge_funcs[2])(std::list<rule_t> &, 
                         std::list<rule_t>::iterator &, std::list<rule_t>::iterator &,
                         bit_range_t*, bit_observation_t*, bit_range_t*, bit_observation_t*,
                         bit_range_t*, bit_observation_t*, bit_range_t*, bit_observation_t*) = 
      { merge_duplicate_bit_ranges, collapse_bit_ranges };

  for(auto merge_func: merge_funcs) {
    for(auto &kv: rules) {
      /* If there are fewer than two rules for this instruction, there's
       * nothing to merge. */
      if(kv.second.size() < 2) continue;

      kv.second.sort(rule_comparator);

      curr_rule = std::next(kv.second.begin());
      while(curr_rule != kv.second.end()) {
        prev_rule = std::prev(curr_rule);
 
        if(prev_rule->type != RULE_TYPE_TAINT || curr_rule->type != RULE_TYPE_TAINT) {
          curr_rule++;
          continue;
        }
 
        src_range = &curr_rule->rule.first;
        src_obs   = &src_range->first;
  
        src_range_prev = &prev_rule->rule.first;
        src_obs_prev   = &src_range_prev->first;
  
        dst_range = &curr_rule->rule.second;
        dst_obs   = &dst_range->first;
  
        dst_range_prev = &prev_rule->rule.second;
        dst_obs_prev   = &dst_range_prev->first;
  
        /* Don't merge ranges on different operands */
        if(src_obs->first != src_obs_prev->first) { curr_rule++; continue; }
        if(dst_obs->first != dst_obs_prev->first) { curr_rule++; continue; }

        merge_func(kv.second, prev_rule, curr_rule, 
                   src_range_prev, src_obs_prev, src_range, src_obs,
                   dst_range_prev, dst_obs_prev, dst_range, dst_obs);
      }
    }
  }
}


static void
simplify_rules(char granularity, 
               std::map<insn_descriptor_t, insn_props_t> &insn_descr2props)
{
  set_granularity(granularity, insn_descr2props);
  merge_bit_ranges();
}


/******************************************************************************
 *                            Rulefile generation                             *
 ******************************************************************************/

static std::string
generate_predicate_equal_str(const insn_descriptor_t &insn)
{
  size_t i;
  std::string s;
  const std::set<gpreg_state_t> *reg_states;

  s = "";
  if(predicate_states[insn][false].size() == 1) {
    s += "!(";
    i = 0;
    reg_states = &(*predicate_states[insn][false].begin());
    for(auto r: *reg_states) {
      if(i++ > 0) s += " && ";
      s += gpreg_idx_to_str(r.first) + "==" + to_string(r.second);
    }
    s += ")";
  } else if(predicate_states[insn][true].size() == 1) {
    i = 0;
    reg_states = &(*predicate_states[insn][true].begin());
    for(auto r: *reg_states) {
      if(i++ > 0) s += " && ";
      s += gpreg_idx_to_str(r.first) + "==" + to_string(r.second);
    }
  }

  return s;
}


static std::string
generate_predicate_dnf_str(const insn_descriptor_t &insn, std::set<gpreg_bit_t> &predicate)
{
  size_t i;
  std::set<std::vector<uint8_t> > *predicate_states;
  std::set<std::string> disjuncts;
  std::string s;

  predicate_states = &taken_predicates[insn];
  for(auto &state: *predicate_states) {
    i = 0;
    s = "(";
    for(auto bit: predicate) {
      if(state[i] == 2) continue; /* Skip don't care values */
      if(i > 0) s += " && ";

      if(!state[i]) s += "!";
      s += gpreg_bit_to_str(bit);

      i++;
    }
    s += ")";

    if(s != "()") {
      disjuncts.insert(s);
    }
  }

  i = 0;
  s = "";
  for(auto &d: disjuncts) {
    if(i++ > 0) s += " || ";
    s += d;
  }

  return s;
}


static std::string
generate_predicate_str(const insn_descriptor_t &insn, std::set<gpreg_bit_t> &predicate)
{
  /* This is optimized to generate relatively compact predicate formulas for two
   * common cases of predicated instructions that occur on most platforms:
   * - instructions predicated on certain flag bits
   * - instructions predicated on a specific (general purpose) register value
   */

  if(predicate_states[insn][false].size() == 1
     || predicate_states[insn][true].size() == 1) {
    /* The instruction is (not) taken in only one case, when the predicate state
     * has a specific value. Emit a condition string expressing that value. For
     * example, on x86, rep stosb instructions will run if and only if !(rcx == 0) */
    return generate_predicate_equal_str(insn);
  } else {
    /* The instruction is (not) taken in more than one case. Generate a DNF expression
     * that records the predicate bit values that lead to taking the instruction. 
     * For example, on x86, cmovg will run if and only if
     *   (!eflags.6 && !eflags.7 && !eflags.11)
     *   || (!eflags.6 && eflags.7 && eflags.11) 
     *
     * XXX: Future work: it would be nifty to optimize cases like this example to
     * a more compact form like !eflags.6 && eflags.7==eflags.11 */
    return generate_predicate_dnf_str(insn, predicate);
  }
}


static std::map<bit_range_t, std::list<bit_range_t> >
group_insn_rules(std::list<rule_t> &rules)
{
  std::map<bit_range_t, std::list<bit_range_t> > grouped_rules;

  for(auto &r: rules) {
    if(r.type != RULE_TYPE_TAINT) continue;
    grouped_rules[r.rule.second].push_back(r.rule.first);
  }

  return grouped_rules;
}


static void
build_dependency_graph(std::map<bit_range_t, std::list<bit_range_t> > &grouped_rules, 
                       dependency_graph_t &G)
{
  dependency_node_t src, dst;

  for(std::map<bit_range_t, std::list<bit_range_t> >::iterator it = grouped_rules.begin(); 
      it != grouped_rules.end(); it++) {
    src = dependency_node_t();
    dst = dependency_node_t();

    src.ranges.push_back(it->first);
    for(auto &b: it->second) dst.ranges.push_back(b);

    G.edges[src].insert(dst);
  }
}


#define NODE_STATE_UNEXPLORED 0
#define NODE_STATE_EXPLORED   1
#define NODE_STATE_ACTIVE     2

static void
__detect_dependency_cycles(dependency_graph_t &G, const dependency_node_t &src,
                           std::list<dependency_node_t> &path,
                           std::list<std::list<dependency_node_t> > &cycles,
                           std::map<dependency_node_t, unsigned> &node_state)
{
  if(node_state[src] == NODE_STATE_ACTIVE) {
    /* Cycle detected, copy current path into list of cycles, then remove
     * all nodes from the copied path that precede the start of the cycle */
    cycles.push_back(path);
    while(!cycles.back().front().equals(src)) {
      cycles.back().pop_front();
    }
  } else if(node_state[src] == NODE_STATE_EXPLORED) {
    return;
  } else {
    node_state[src] = NODE_STATE_ACTIVE;
    path.push_back(src);
    for(auto &dst: G.edges[src]) {
      __detect_dependency_cycles(G, dst, path, cycles, node_state);
    }
    node_state[src] = NODE_STATE_EXPLORED;
    path.pop_back();
  }
}


static std::set<std::list<dependency_node_t> >
detect_dependency_cycles(dependency_graph_t &G)
{
  std::list<dependency_node_t> path;
  std::list<std::list<dependency_node_t> > cycles;
  std::map<dependency_node_t, unsigned> node_state;

  for(auto &kv: G.edges) {
    /* Some cycles may be unreachable from a particular starting point. */
    if(node_state[kv.first] == NODE_STATE_UNEXPLORED) {
      path.clear();
      __detect_dependency_cycles(G, kv.first, path, cycles, node_state);
    }
  }

  return std::set<std::list<dependency_node_t> >(std::begin(cycles), std::end(cycles));
}


static std::map<std::list<bit_range_t>, unsigned>
generate_tmp_vars(std::map<bit_range_t, std::list<bit_range_t> > &grouped_rules)
{
  unsigned id;
  std::map<std::list<bit_range_t>, unsigned> tmp_vars;
  dependency_graph_t G;
  std::set<std::list<dependency_node_t> > cycles;

  build_dependency_graph(grouped_rules, G);
  /* Detect cycles in dependency graph; for now we only consider cycles where 
   * src and dst lists match exactly, not cases like 
   * 0[0:1] = 1[0:1] | 1[1:2]; 1[0:1] = 0[0:1] */
  cycles = detect_dependency_cycles(G);

  // TODO: make a tmp var for ONLY the last src node in the cycle (they can be longer than two nodes) to break the cycle, i.e.
  //         A = B
  //         B = C
  //         C = D
  //         D = A
  //       In this case it's enough to create tmp var for A to break the cycle, i.e.
  //         tmp = A
  //         A   = B
  //         B   = C
  //         C   = D
  //         D   = tmp
  for(auto &c: cycles) {
    /* Create tmp var for c.back() */
  }

  for(auto &gr: grouped_rules) tmp_vars[gr.second]++;

  id = 0;
  for(std::map<std::list<bit_range_t>, unsigned>::iterator it = tmp_vars.begin(); it != tmp_vars.end(); ) {
    if(it->second > 1) {
      it->second = id++;
      it++;
// TODO: else if this list was marked by the cycle detector to become a tmp var
    } else {
      it = tmp_vars.erase(it);
    }
  }

  return tmp_vars;
}


static void
log_hardcoded_stack_read_rule(FILE *f, std::string &pred_str, const insn_descriptor_t &insn, 
                              const bit_range_t *dst_range, std::map<insn_descriptor_t, insn_props_t> &insn_descr2props)
{
  /* This is a 'companion' rule emitted for stack read operations. The normal rule
   * propagates taint from the read source to the read destination. This companion 
   * rule additionally propagates taint from the stack pointer to the read destination.
   * The idea is that if the stack pointer is tainted, the adversary controls the 
   * result of the stack read. */

  const bit_observation_t *dst_obs;
  unsigned dst_len, stack_ptr_index;

  dst_obs = &dst_range->first;
  dst_len = dst_obs->second + dst_range->second;

  for(stack_ptr_index = 0; 
      stack_ptr_index < insn_descr2props[insn].op_summary.size(); 
      stack_ptr_index++) {
    if(*(insn_descr2props[insn].op_summary[stack_ptr_index].name) == std::string(gpreg_names[arch_gpreg_idx(SP_REG)])) {
      break;
    }
  }

  if(stack_ptr_index == insn_descr2props[insn].op_summary.size()) {
    /* Cannot find stack pointer operand, do not emit companion rule; 
     * this should never happen. */
    print_warn("Stack read without associated stack pointer operand!");
    return;
  }

  verbose(3, "Emitting hardcoded stack pointer taint propagation rule for insn '%s %s'", 
          insn.first.c_str(), insn.second.c_str());
  fprintf(f, "  if %s then %u[%u:%u] |~ %u[0:%lu]\n", 
          pred_str.c_str(), 
          dst_obs->first, dst_obs->second, dst_len,
          stack_ptr_index, GPREG_SIZE);
}


static void
maybe_log_hardcoded_rule(FILE *f, std::string &pred_str, const insn_descriptor_t &insn, 
                         const bit_range_t *dst_range, const std::list<bit_range_t> &src_list,
                         std::map<insn_descriptor_t, insn_props_t> &insn_descr2props)
{
  const bit_observation_t *src_obs;

  for(auto &src_range: src_list) {
    src_obs = &src_range.first;

    if(strstr(insn_descr2props[insn].op_summary[src_obs->first].name->c_str(), "stack")
       && insn_descr2props[insn].op_summary[src_obs->first].access & Operand::OP_AC_READ) {
      log_hardcoded_stack_read_rule(f, pred_str, insn, dst_range, insn_descr2props);
    }
  }
}


static void
log_src_expression(FILE *f, const std::list<bit_range_t> &src_list)
{
  unsigned i, src_len;
  const bit_observation_t *src_obs;

  i = 0;
  for(auto &src_range: src_list) {
    if(i++ > 0) fprintf(f, " | ");

    src_obs = &src_range.first;
    src_len = src_obs->second + src_range.second;

    fprintf(f, "%u[%u:%u]", src_obs->first, src_obs->second, src_len);
  }
}


static int
log_rules(std::string &log, char granularity,
          std::map<insn_descriptor_t, insn_props_t> &insn_descr2props,
          insn_predicates_t &predicates)
{
  FILE *f;
  char assignment_sym;
  const bit_range_t *dst_range;
  const bit_observation_t *dst_obs;
  unsigned dst_len;
  std::string pred_str;
  std::map<bit_range_t, std::list<bit_range_t> > grouped_rules;
  std::map<std::list<bit_range_t>, unsigned> tmp_vars;

  verbose(1, "Writing rules file '%s'", log.c_str());
  f = fopen(log.c_str(), "w");
  if(!f) {
    print_err("Failed to open rule file '%s'\n", log.c_str());
    return -1;
  }

  fprintf(f, ":%c:\n\n", granularity);

  if(!rules.size()) fprintf(f, "{.}\n\n");
  for(auto &kv: rules) {
    fprintf(f, "%s %s {\n", kv.first.first.c_str(), kv.first.second.c_str());

    pred_str = "T"; /* No predicate */
    if(!taken_predicates[kv.first].empty()) {
      pred_str = generate_predicate_str(kv.first, predicates[kv.first]);
      if(pred_str == "()" || pred_str.empty()) pred_str = "T";
    }

    if(kv.second.begin()->type == RULE_TYPE_LEA) {
      if(granularity == 'b') kv.second.begin()->copy_obs.len *= 8;

      fprintf(f, "  if %s then %u[0:%u] = @%u\n", 
              pred_str.c_str(), 
              kv.second.begin()->copy_obs.dst,
              kv.second.begin()->copy_obs.len,
              kv.second.begin()->copy_obs.src);
    }

    for(auto &rule: kv.second) {
      if(rule.type == RULE_TYPE_CLEAR) {
        fprintf(f, "  if %s then clear(%u)\n", pred_str.c_str(), rule.dst_index);
      } else if(rule.type == RULE_TYPE_PREDICATE_TAINT) {
        assignment_sym = (granularity != 'b') ? '~' : '=';
        fprintf(f, "  if %s then %u[0:%u] %c ", 
                pred_str.c_str(),
                rule.dst_index, 
                insn_descr2props[kv.first].op_summary[rule.dst_index].size, 
                assignment_sym);
        pred_str = "";
        for(auto &pred: *rule.predicate_bits) {
          fprintf(f, "%s%u.%u", pred_str.c_str(), gpreg_bit_to_op_idx(pred, kv.first, insn_descr2props), pred.second);
          pred_str = " | ";
        }
        fprintf(f, "\n");
      }
    }

    grouped_rules = group_insn_rules(kv.second);
    tmp_vars = generate_tmp_vars(grouped_rules);

    for(auto &tmp: tmp_vars) {
      fprintf(f, "  $tmp%u = ", tmp.second);
      log_src_expression(f, tmp.first);
      fprintf(f, "\n");
    }

    for(auto &gr: grouped_rules) {
      dst_range = &gr.first;
      dst_obs   = &dst_range->first;
      dst_len   = dst_obs->second + dst_range->second;

      assignment_sym = '=';
      if(granularity != 'b' 
         && insn_descr2props[kv.first].op_summary[dst_obs->first].flags) {
        /* Always print flags at bit granularity */
        fprintf(f, "  if %s then %u.%u",
                pred_str.c_str(), dst_obs->first, dst_obs->second);
        if(dst_len > dst_obs->second+1) fprintf(f, "-%u", dst_len);
        assignment_sym = '~';
      } else {
        fprintf(f, "  if %s then %u[%u:%u]",
                pred_str.c_str(), dst_obs->first, dst_obs->second, dst_len);
      }

      if(insn_descr2props[kv.first].op_summary[dst_obs->first].access & Operand::OP_AC_READ) {
        /* If the dst operand of the rule is also read (not just written), then we
         * combine its taint with the taint of the src operand. */
        fprintf(f, " |%c ", assignment_sym);
      } else {
        /* If the dst operand is not read, then its new taint is determined fully by
         * the src operands (not by its old taint value). */
        fprintf(f, " %c ", assignment_sym);
      }

      if(tmp_vars.count(gr.second)) {
        fprintf(f, "$tmp%u", tmp_vars[gr.second]);
      } else {
        /* TODO: if we adapt the cycle detector to find cases like 0[0:8] = 1[0:8] | $tmp0, 
         * we'll also have to implement support here */
        log_src_expression(f, gr.second);
      }

      fprintf(f, "\n");

      /* Emit a hardcoded 'companion' rule, if any */
      maybe_log_hardcoded_rule(f, pred_str, kv.first, dst_range, gr.second, insn_descr2props);
    }

    fprintf(f, "}\n\n");
  }

  if(!special_case_rules.size()) fprintf(f, "{.}\n\n");
  for(auto &sc: special_case_rules) {
    fprintf(f, "%s\n", sc.c_str());
  }
  fprintf(f, "\n");

  fclose(f);

  return 0;
}


/******************************************************************************
 *                                    Root                                    *
 ******************************************************************************/

int
deduce_taint_rules(observations_map_t &observations, 
                   insn_history_t &insn_history,
                   std::map<insn_descriptor_t, insn_props_t> &insn_descr2props,
                   insn_predicates_t &predicates, 
                   unsigned seeds, char granularity, std::string &log)
{
  derive_hypotheses(observations);
  for(auto &kv: observations) {
    if(find_taken_predicates(kv.first, observations, predicates, seeds) < 0) {
      print_err("Error finding instruction predicates");
      return -1;
    }
  }

  emit_rules(observations, seeds, insn_descr2props, predicates);
  simplify_rules(granularity, insn_descr2props);

  detect_special_cases(observations, insn_descr2props, seeds);

  if(log_rules(log, granularity, insn_descr2props, predicates) < 0) return -1;

  return 0;
}

