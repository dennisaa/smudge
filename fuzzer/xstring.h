#ifndef SMUDGE_XSTRING_H
#define SMUDGE_XSTRING_H

#include <stdint.h>
#include <string>

#include "arch.h"

std::string to_string       (int i, int hex = 0);
std::string to_string       (unsigned i, int hex = 0);
std::string to_string       (gpreg_t i, int hex = 0);
std::string to_string       (uint64_t i, int hex = 0);
std::string to_string       (bool b);
std::string to_string       (float f);
std::string to_string       (double d);
std::string to_string       (char *s);
std::string chain           (std::string s);

std::string replace_char       (std::string s, char c, char d);
std::string trim               (std::string s);
std::vector<std::string> split (std::string s);
std::vector<std::string> split (const std::string &s, char delimiter);
std::string white_collapse     (std::string s);
std::string white_remove       (std::string s);
std::string filter_alphabet    (std::string s, std::string alphabet);
std::string substr_between     (std::string s, std::string sl, std::string sr);
std::string head               (std::string s, size_t len);
std::string tail               (std::string s, size_t len);
std::string bin2hex            (std::string s);
std::string hex2bin            (std::string s);

std::string fmt_fsize       (unsigned long long n);
std::string fmt_fsize       (std::string s);

int         is_whitespace   (char c);
void        lowercase       (char *s);
void        uppercase       (char *s);
void        print_hex       (char *s, int len, int show_ascii, int newline = 1);
void        hexdump         (FILE *out, void *buf, size_t len, char *prefix = NULL, size_t wlen = 8, size_t rlen = 32, int show_ascii = 1);

#endif /* SMUDGE_XSTRING_H */

