%{

#include <string.h>
#include <stdlib.h>

#ifndef DEBUG
#define DEBUG 0
#endif

#if !DEBUG
#include "smudge.tab.h"
void update_loc (YYLTYPE*, char*);
#define YY_USER_ACTION update_loc(&yylloc, yytext);

#else
#include <stdio.h>

enum {
  MODE, NAME, STACK_REF, NUMBER, ACCESS, TMP, TAINT, BIT_TAINT, PREDICATE, EDGE_CASE, ADDR_OF, ACTION,
  LPAREN, RPAREN, LBRACE, RBRACE, DOT, COMMA, COLON, EQ, OR, CONGR, OR_EQ, OR_CONGR, NONE
};
#endif

void parse_str       ();
void parse_int       ();
void parse_mode      ();
void parse_tmp       ();
void parse_predicate ();
void parse_edge_case ();

%}

%option yylineno

delim		[ \t\n]
ws		{delim}+
letter		[a-zA-Z]
digit		[0-9]

comment		#.*
mode		:[bBw]:
name		{letter}+
stack_ref	"[stack"[\-\+]{digit}+"]"
number		{digit}+
access		[rmsi]{number}[RW]*p?
tmp		\$tmp{number}
taint		{number}\[{number}:{number}\]
bit_taint	{number}\.{number}
predicate	"if "[^ ].*" then"
edge_case	"edge_case"\({name}\)
addr_of		@{number}
action		{letter}+\({number}\)
none		"{.}"

%%

{ws}|{comment}	{}
{mode}		{ parse_mode();      if(DEBUG) printf("MODE\n");       else return MODE;       }
{name}		{ parse_str();       if(DEBUG) printf("NAME\n");       else return NAME;       }
{stack_ref}	{ parse_str();       if(DEBUG) printf("STACK_REF\n");  else return STACK_REF;  }
{number}	{ parse_int();       if(DEBUG) printf("NUMBER\n");     else return NUMBER;     }
{access}	{ parse_str();       if(DEBUG) printf("ACCESS\n");     else return ACCESS;     }
{tmp}		{ parse_tmp();       if(DEBUG) printf("TMP\n");        else return TMP;        }
{taint}		{ parse_str();       if(DEBUG) printf("TAINT\n");      else return TAINT;      }
{bit_taint}	{ parse_str();       if(DEBUG) printf("BIT_TAINT\n");  else return BIT_TAINT;  }
{predicate}	{ parse_predicate(); if(DEBUG) printf("PREDICATE\n");  else return PREDICATE;  }
{edge_case}	{ parse_edge_case(); if(DEBUG) printf("EDGE_CASE\n");  else return EDGE_CASE;  }
{addr_of}	{ parse_str();	     if(DEBUG) printf("ADDR_OF\n");    else return ADDR_OF;    }
{action}	{ parse_str();       if(DEBUG) printf("ACTION\n");     else return ACTION;     }
{none}		{                    if(DEBUG) printf("NONE\n");       else return NONE;       }
\(		{ parse_str();       if(DEBUG) printf("LPAREN\n");     else return LPAREN;     }
\)		{ parse_str();       if(DEBUG) printf("RPAREN\n");     else return RPAREN;     }
\{		{ parse_str();       if(DEBUG) printf("LBRACE\n");     else return LBRACE;     }
\}		{ parse_str();       if(DEBUG) printf("RBRACE\n");     else return RBRACE;     }
\.		{ parse_str();       if(DEBUG) printf("DOT\n");        else return DOT;        }
,		{ parse_str();       if(DEBUG) printf("COMMA\n");      else return COMMA;      }
:		{ parse_str();       if(DEBUG) printf("COLON\n");      else return COLON;      }
=		{ parse_str();       if(DEBUG) printf("EQ\n");         else return EQ;         }
\|		{ parse_str();       if(DEBUG) printf("OR\n");         else return OR;         }
~		{ parse_str();       if(DEBUG) printf("CONGR\n");      else return CONGR;      }
\|=		{ parse_str();       if(DEBUG) printf("OR_EQ\n");      else return OR_EQ;      }
\|~		{ parse_str();       if(DEBUG) printf("OR_CONGR\n");   else return OR_CONGR;   }

%%

#if !DEBUG
void
update_loc(YYLTYPE *loc, char *text)
{
  int i;

  loc->first_line   = loc->last_line;
  loc->first_column = loc->last_column;

  for(i = 0; text[i] != '\0'; i++) {
    if(text[i] == '\n') {
      loc->last_line++;
      loc->last_column = 0;
    } else {
      loc->last_column++;
    }
  }
}
#endif


void
store_str(char *s)
{
#if DEBUG
  //printf("%s\n", s);
#else
  yylval.text = s;
#endif
}


void
store_int(int i)
{
#if DEBUG
  //printf("%d\n", i);
#else
  yylval.num = i;
#endif
}


void
parse_str()
{
  store_str(strdup(yytext));
}


void
parse_int()
{
  store_int((int)strtoul(yytext, NULL, 0));
}


void
parse_mode()
{
  store_str(strndup(&yytext[1], 1));
}


void
parse_tmp()
{
  store_str(strndup(&yytext[1], yyleng-1));
}


void
parse_predicate()
{
  store_str(strndup(&yytext[3], yyleng-8));
}


void
parse_edge_case()
{
  store_str(strndup(&yytext[10], yyleng-11));
}

