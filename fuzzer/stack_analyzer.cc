#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <unordered_map>
#include <string>

#include "log.h"
#include "xstring.h"
#include "stack_analyzer.h"

int
detect_stack_access_offset(std::string &insn, unsigned step, int *offset, short *rw)
{
  static std::unordered_map< std::string, std::pair<int, short> > offset_cache;
  FILE *cmd_out;
  int delta;
  short rw_tmp;
  char cmd[128], *buf;
  size_t n;
  ssize_t nread;

  if(offset_cache.find(insn) != offset_cache.end()) {
    (*offset) = offset_cache[insn].first;
    (*rw)     = offset_cache[insn].second;
    return 0;
  }

  sprintf(cmd, "./stack-analyzer \"%s\" %u 2>/dev/null", bin2hex(insn).c_str(), step);
  cmd_out = popen(cmd, "r");
  if(!cmd_out) {
    print_err("Command failed (1): '%s'", cmd);
    return -1;
  }

  buf = NULL;
  n   = 0;
  nread = getline(&buf, &n, cmd_out);
  if(!nread || !buf) {
    print_err("Command failed (2): '%s'", cmd);
    pclose(cmd_out);
    if(buf) free(buf);
    return -1;
  }

  delta  = (int)strtol(buf, NULL, 0);
  rw_tmp = 0;
  if(strchr(buf, 'r')) rw_tmp |= 0x10;
  if(strchr(buf, 'w')) rw_tmp |= 0x01;

  free(buf);

  if(pclose(cmd_out) > 0) {
    print_err("Command failed (3): '%s'", cmd);
    return -1;
  }

  (*offset) = delta;
  (*rw)     = rw_tmp;

  offset_cache[insn] = std::pair<int, short>(delta, rw_tmp);

  /* Kill possible orphan processes */
  if(system("killall stack-analyzer > /dev/null 2>&1")) {}

  return 0;
}

