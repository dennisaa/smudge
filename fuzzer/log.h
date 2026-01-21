#ifndef SMUDGE_LOG_H
#define SMUDGE_LOG_H

extern int verbosity;
extern int warnings;

bool verbosity_set (int level);

void verbose       (int level, char const *fmt, ...);
void verbose_noeol (int level, char const *fmt, ...);
void print_warn    (char const *fmt, ...);
void print_err     (char const *fmt, ...);

#endif /* SMUDGE_LOG_H */

