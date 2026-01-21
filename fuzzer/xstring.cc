#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include <string>
#include <sstream>
#include <iterator>
#include <vector>
#include <algorithm>

#include "xstring.h"

std::string
to_string(int i, int hex)
{
  std::ostringstream ss;

  ss << (hex ? std::hex : std::dec) << i;
  return ss.str();
}


std::string
to_string(unsigned i, int hex)
{
  std::ostringstream ss;
  ss << (hex ? std::hex : std::dec) << i;
  return ss.str();
}


std::string
to_string(uint64_t i, int hex)
{
  std::ostringstream ss;
  ss << (hex ? std::hex : std::dec) << i;
  return ss.str();
}


std::string
to_string(gpreg_t i, int hex)
{
  std::ostringstream ss;
  ss << (hex ? std::hex : std::dec) << i;
  return ss.str();
}
 

std::string
to_string(bool b)
{
  return b ? "true" : "false";
}


std::string
to_string(float f)
{
  std::ostringstream ss;

  ss << f;
  return ss.str();
}


std::string
to_string(double d)
{
  std::ostringstream ss;

  ss << d;
  return ss.str();
}


std::string
to_string(char *s)
{
  return std::string(s);
}


std::string
chain(std::string s)
{
  return s;
}


std::string
replace_char(std::string s, char c, char d)
{
  std::string r;

  r = std::string(s);
  std::replace(r.begin(), r.end(), c, d);

  return r;
}


std::string
trim(std::string s)
{
  size_t i, j;

  if(s.empty()) {
    return s;
  }

  i = s.find_first_not_of(" \t\r\n\f\v");
  if(i == std::string::npos) {
    i = 0;
  }

  j = s.find_last_not_of(" \t\r\n\f\v")+1;
  if(j == std::string::npos) {
    j = s.size();
  }

  return s.substr(i, j-i);
}


std::vector<std::string>
split(std::string s)
{ 
  std::istringstream buf(s);
  std::vector<std::string> ret;

  std::copy(std::istream_iterator<std::string>(buf), 
            std::istream_iterator<std::string>(),
            std::back_inserter(ret));

  return ret;
}


std::vector<std::string>
split(const std::string &s, char delimiter)
{
  std::vector<std::string> tokens;
  std::string token;

  std::istringstream token_stream(s);
  while(std::getline(token_stream, token, delimiter)) {
    tokens.push_back(token);
  }

  return tokens;
}


std::string
white_collapse(std::string s)
{
  size_t i;

  i = 0;
  while(i < s.size()-1) {
    if(is_whitespace(s[i]) && is_whitespace(s[i+1])) {
      s.erase(i, 1);
      s[i] = ' ';
    } else {
      i++;
    }
  }

  return s;
}


std::string
white_remove(std::string s)
{
  size_t i;

  i = 0;
  while(i < s.size()) {
    if(is_whitespace(s[i])) {
      s.erase(i, 1);
    } else {
      i++;
    }
  }

  return s;
}


std::string
filter_alphabet(std::string s, std::string alphabet)
{
  size_t i;

  i = 0;
  while(i < s.size()) {
    if(alphabet.find_first_of(s[i]) == std::string::npos) {
      s.erase(i, 1);
    } else {
      i++;
    }
  }

  return s;
}


std::string
substr_between(std::string s, std::string sl, std::string sr)
{
  size_t n, m;

  n = s.find(sl);
  if(n == std::string::npos) {
    return "";
  }

  m = s.find(sr, n);
  if(m == std::string::npos) {
    return "";
  }

  return s.substr(n+sl.size(), m-(n+sl.size()));
}


std::string
head(std::string s, size_t len)
{
  return s.substr(0, len);
}


std::string
tail(std::string s, size_t len)
{
  size_t start;

  if(len < s.size()) {
    start = s.size()-len;
  } else {
    start = 0;
  }

  return s.substr(start, len);
}


std::string
bin2hex(std::string s)
{
  size_t i;
  std::string hex, H = "0123456789abcdef";

  hex = "";
  for(i = 0; i < s.size(); i++) {
    hex += H[(s[i] >> 4) & 0x0f];
    hex += H[s[i] & 0x0f];
  }

  return hex;
}


std::string
hex2bin(std::string s)
{
  size_t i;
  unsigned b;
  std::string bin;

  if(s.size() % 2) {
    return "";
  }

  bin = "";
  for(i = 0; i < s.size(); i += 2) {
    sscanf(s.substr(i, 2).c_str(), "%x", &b);
    bin += (unsigned char)b;
  }

  return bin;
}


std::string
fmt_fsize(unsigned long long n)
{
  int i;
  double d;
  char buf[256];
  const char *units[] = {"B", "kB", "MB", "GB", "TB", "PB", "EB", "ZB", "YB"};

  i = 0;
  d = (double)n;
  while(d > 1024) {
    d /= 1024;
    i++;
  }

  snprintf(buf, sizeof(buf), "%.1f %s", d, units[i]);

  return std::string(buf);
}


std::string
fmt_fsize(std::string s)
{
  return fmt_fsize(strtoull(s.c_str(), NULL, 0));
}


int
is_whitespace(char c)
{
  std::string w = " \t\r\n\f\v";

  return w.find_first_of(c) != std::string::npos;
}


void
lowercase(char *s)
{
  /* XXX: ASCII only */

  while(*s) {
    if((*s) >= 'A' && (*s) <= 'Z') {
      (*s) += ('a' - 'A');
    }
    s++;
  }
}


void
uppercase(char *s)
{
  /* XXX: ASCII only */

  while(*s) {
    if((*s) >= 'a' && (*s) <= 'z') {
      (*s) -= ('a' - 'A');
    }
    s++;
  }
}


void
print_hex(char *s, int len, int show_ascii, int newline)
{
    int i;

    for(i = 0; i < len; i++) {
        if((int)s[i] > 31 && (int)s[i] < 127 && show_ascii) {
            printf("%c", s[i]);
        } else {
            printf("%02x", (unsigned char)s[i]);
        }
    }
    if(newline) {
      printf("\n");
    }
}


void 
hexdump(FILE *out, void *buf, size_t len, 
        char *prefix, size_t wlen, size_t rlen, int show_ascii) 
{
  size_t i, j, k;
  unsigned char *buf_ptr;

  if(!out || !buf) {
    return;
  }

  i = 0;
  wlen = wlen > 0 ? wlen : 1;
  rlen = rlen > 0 ? rlen : 1;
  buf_ptr = (unsigned char*)buf;
  while(i < len) {
    if(prefix) {
      fprintf(out, "%s", prefix);
    }

    fprintf(out, "%08lx  ", (unsigned long)i);

    for(j = 0; j < rlen && i + j < len; ++j) {
      if(j && (j % wlen) == 0) {
        fprintf(out, " ");
      }
      fprintf(out, "%02x", buf_ptr[i + j]);
    }

    if(show_ascii) {
      if(len - i < rlen) {
        for(k = j; k < rlen; ++k) {
          if(k && (k % wlen) == 0) {
            fprintf(out, " ");
          }
          fprintf(out, "  ");
        }
      }

      fprintf(out, "  | ");

      for(j = 0; j < rlen && i + j < len; ++j) {
        if(buf_ptr[i + j] > 32 && buf_ptr[i + j] < 127) {
          fprintf(out, "%c", buf_ptr[i + j]);
        } else {
          fprintf(out, ".");
        }
      }

      if(len - i < rlen) {
        for(k = 0; k < rlen - len + i; ++k) {
          fprintf(out, " ");
        }
      }

      fprintf(out, " |");
    }

    i = i + j;
    fprintf(out, "\n");
  }
}

