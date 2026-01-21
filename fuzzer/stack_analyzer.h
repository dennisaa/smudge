#ifndef SMUDGE_STACK_ANALYZER_H
#define SMUDGE_STACK_ANALYZER_H

#include <string>

int detect_stack_access_offset (std::string &insn, unsigned step, int *offset, short *rw);

#endif /* SMUDGE_STACK_ANALYZER_H */

