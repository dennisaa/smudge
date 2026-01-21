/* A Bison parser, made by GNU Bison 3.7.5.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_SMUDGE_TAB_H_INCLUDED
# define YY_YY_SMUDGE_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif
/* "%code requires" blocks.  */
#line 8 "smudge.y"


#include "smudge_ir.h"

#define CHECK_ALLOC(name) 			\
  do {						\
    name = malloc(sizeof(*name));		\
    if(!name) {					\
      fprintf(stderr, "Out of memory\n");	\
      return NULL;				\
    } 						\
  } while(0)

void yyerror(arch_t **, char const*);

list_t        *get_list                  (void*);
list_t        *append_list               (list_t*, void*);
arch_t        *create_arch               (taint_mode_t, list_t*, list_t*);
taint_mode_t   get_mode                  (char*);
action_t      *get_action                (char*);
rule_t        *get_rule                  (list_t*, list_t*, list_t*, list_t*);
edge_case_t   *get_edge_case             (char*, char*, char*);
access_t      *get_access                (char*);
ref_t         *get_ref                   (char*, char*);
ref_t         *get_stack_ref             (char*, char*);
taint_step_t  *get_taint_step_tmp        (tmp_store_t*);
taint_step_t  *get_taint_step_taint      (taint_store_t*);
tmp_store_t   *get_tmp_store             (char*, list_t*);
taint_store_t *get_taint_store           (char*, taint_t*, char*, list_t*);
taint_store_t *get_taint_store_addrof    (char*, taint_t*, char*);
taint_store_t *get_taint_store_immediate (char*, char*);
taint_store_t *get_taint_store_tmp       (char*, taint_t*, char*, char*);
taint_t       *get_taint                 (char*, taint_kind_t);


#line 85 "smudge.tab.h"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    MODE = 258,                    /* MODE  */
    NAME = 259,                    /* NAME  */
    STACK_REF = 260,               /* STACK_REF  */
    NUMBER = 261,                  /* NUMBER  */
    ACCESS = 262,                  /* ACCESS  */
    TMP = 263,                     /* TMP  */
    TAINT = 264,                   /* TAINT  */
    BIT_TAINT = 265,               /* BIT_TAINT  */
    PREDICATE = 266,               /* PREDICATE  */
    EDGE_CASE = 267,               /* EDGE_CASE  */
    ADDR_OF = 268,                 /* ADDR_OF  */
    ACTION = 269,                  /* ACTION  */
    NONE = 270,                    /* NONE  */
    LPAREN = 271,                  /* LPAREN  */
    RPAREN = 272,                  /* RPAREN  */
    LBRACE = 273,                  /* LBRACE  */
    RBRACE = 274,                  /* RBRACE  */
    DOT = 275,                     /* DOT  */
    COMMA = 276,                   /* COMMA  */
    COLON = 277,                   /* COLON  */
    EQ = 278,                      /* EQ  */
    OR = 279,                      /* OR  */
    CONGR = 280,                   /* CONGR  */
    OR_EQ = 281,                   /* OR_EQ  */
    OR_CONGR = 282                 /* OR_CONGR  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 49 "smudge.y"

  char           *text;
  int             num;
  list_t         *list;
  taint_mode_t    mode;
  rule_t         *rule;
  edge_case_t    *edge_case;
  access_t       *access;
  ref_t          *ref;
  taint_t        *taint;
  tmp_store_t    *tmp_store;
  taint_store_t  *taint_store;
  taint_step_t   *taint_step;
  arch_t         *arch;

#line 145 "smudge.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif

/* Location type.  */
#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE YYLTYPE;
struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
};
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif


extern YYSTYPE yylval;
extern YYLTYPE yylloc;
int yyparse (arch_t **arch);

#endif /* !YY_YY_SMUDGE_TAB_H_INCLUDED  */
