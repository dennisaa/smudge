%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
%}

%code requires {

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

}

%parse-param {arch_t **arch}

%define parse.error verbose
%locations

%union {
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
}

%token MODE NAME STACK_REF NUMBER ACCESS TMP TAINT BIT_TAINT PREDICATE EDGE_CASE ADDR_OF ACTION NONE
%token LPAREN RPAREN LBRACE RBRACE DOT COMMA COLON EQ OR CONGR OR_EQ OR_CONGR

%type<text>        MODE NAME STACK_REF ACCESS TMP TAINT BIT_TAINT PREDICATE EDGE_CASE ADDR_OF ACTION LPAREN RPAREN LBRACE RBRACE DOT COMMA COLON EQ OR CONGR OR_EQ OR_CONGR assignment
%type<num>         NUMBER
%type<list>        rule_set edge_set mnem_list access_list ref_list taint_list taint_src_list
%type<mode>        mode
%type<rule>        rule
%type<edge_case>   edge_case
%type<access>      access
%type<ref>         ref
%type<taint>       taint taint_src taint_dst
%type<tmp_store>   tmp_store
%type<taint_store> taint_store
%type<taint_step>  taint_step
%type<arch>        architecture

%%

architecture	: mode rule_set edge_set
		  { $$ = create_arch($1, $2, $3); if(!$$) YYABORT; *arch = $$; }
		;

mode		: MODE
		  { $$ = get_mode($1); if($$ == TAINT_MODE_INVALID) YYERROR; }
		;

rule_set	: rule_set rule
		  { $$ = $1; if(!append_list($$, $2)) YYABORT; }
		| rule
		  { $$ = get_list((void*)$1); if(!$$) YYABORT; }
		| NONE
		  { $$ = NULL; }
		;

edge_set	: edge_set edge_case
		  { $$ = $1; if(!append_list($$, $2)) YYABORT; }
		| edge_case
		  { $$ = get_list((void*)$1); if(!$$) YYABORT; }
		| NONE
		  { $$ = NULL; }
		;

rule		: mnem_list access_list LPAREN ref_list RPAREN LBRACE taint_list RBRACE
		  { $$ = get_rule($1, $2, $4, $7); if(!$$) YYABORT; }
		| mnem_list access_list LBRACE taint_list RBRACE
		  { $$ = get_rule($1, $2, NULL, $4); if(!$$) YYABORT; }
                | mnem_list LPAREN ref_list RPAREN LBRACE taint_list RBRACE
                  { $$ = get_rule($1, NULL, $3, $6); if(!$$) YYABORT; }
		;

edge_case	: EDGE_CASE COLON PREDICATE ACTION
		  { $$ = get_edge_case($1, $3, $4); if(!$$) YYABORT; }
		;

mnem_list	: mnem_list NAME
		  { $$ = $1; if(!append_list($$, $2)) YYABORT; }
		| NAME
		  { $$ = get_list((void*)$1); if(!$$) YYABORT; }
		;

access_list	: access_list access
		  { $$ = $1; if(!append_list($$, $2)) YYABORT; }
		| access
		  { $$ = get_list((void*)$1); if(!$$) YYABORT; }
		;

ref_list	: ref_list COMMA ref
		  { $$ = $1; if(!append_list($$, $3)) YYABORT; }
		| ref
		  { $$ = get_list((void*)$1); if(!$$) YYABORT; }
		;

access		: ACCESS
		  { $$ = get_access($1); if(!$$) YYABORT; }

ref		: NAME DOT ACCESS
		  { $$ = get_ref($1, $3); if(!$$) YYABORT; }
		| STACK_REF DOT ACCESS
		  { $$ = get_stack_ref($1, $3); if(!$$) YYABORT; }
		;

taint_list	: taint_list taint_step
		  { $$ = $1; if(!append_list($$, $2)) YYABORT; }
		| taint_step
		  { $$ = get_list((void*)$1); if(!$$) YYABORT; }
		;

taint_step	: tmp_store
		  { $$ = get_taint_step_tmp($1); if(!$$) YYABORT; }
		| taint_store
		  { $$ = get_taint_step_taint($1); if(!$$) YYABORT; }
		;

tmp_store	: TMP EQ taint_src_list
		  { $$ = get_tmp_store($1, $3); if(!$$) YYABORT; }
		;

taint_store	: PREDICATE taint_dst assignment taint_src_list
		  { $$ = get_taint_store($1, $2, $3, $4); if(!$$) YYABORT; }
		| PREDICATE taint_dst EQ ADDR_OF
		  { $$ = get_taint_store_addrof($1, $2, $4); if(!$$) YYABORT; }
		| PREDICATE ACTION
		  { $$ = get_taint_store_immediate($1, $2); if(!$$) YYABORT; }
		| PREDICATE taint_dst assignment TMP
		  { $$ = get_taint_store_tmp($1, $2, $3, $4); if(!$$) YYABORT; }
		;

taint_dst	: taint
		  { $$ = $1; }
		;

assignment	: EQ
		  { $$ = $1; }
		| CONGR
		  { $$ = $1; }
		| OR_EQ
		  { $$ = $1; }
		| OR_CONGR
		  { $$ = $1; }
		;

taint_src_list	: taint_src_list OR taint_src
		  { $$ = $1; if(!append_list($$, $3)) YYABORT; }
		| taint_src
		  { $$ = get_list((void*)$1); if(!$$) YYABORT; }
		;

taint_src	: taint
		  { $$ = $1; }
		;

taint		: TAINT
		  { $$ = get_taint($1, TAINT_KIND_MODE_DEFINED); if(!$$) YYABORT; }
		| BIT_TAINT
		  { $$ = get_taint($1, TAINT_KIND_BIT); if(!$$) YYABORT; }
		;

%%

void
yyerror(arch_t **a, char const *s)
{
  fprintf(stderr, "ERROR line %d column %d: %s\n", yylloc.first_line, yylloc.first_column, s);
}


list_t*
get_list(void *data)
{
  list_t *l;

  CHECK_ALLOC(l);

  l->data = data;
  l->next = NULL;

  return l;
}


list_t*
append_list(list_t *l, void *data)
{
  list_t *m;

  m = get_list(data);
  if(!m) return NULL;

  while(l->next) l = l->next;
  l->next = m;

  return m;
}


arch_t*
create_arch(taint_mode_t mode, list_t *rules, list_t *edge_cases)
{
  arch_t *arch;

  arch = malloc(sizeof(*arch));
  if(!arch) {
    fprintf(stderr, "Out of memory\n");
    return NULL;
  }

  arch->mode       = mode;
  arch->rules      = rules;
  arch->edge_cases = edge_cases;

  return arch;
}


taint_mode_t
get_mode(char *mode)
{
  switch(*mode) {
  case 'b':
    return TAINT_MODE_BIT;
  case 'B':
    return TAINT_MODE_BYTE;
  case 'w':
    return TAINT_MODE_WORD;
  default:
    /* Should never be reached; prevented by the lexer */
    fprintf(stderr, "Invalid taint mode marker\n");
    return TAINT_MODE_INVALID;
  }
}


action_t*
get_action(char *descr)
{
  char *operand, *tok;
  action_t *a;

  CHECK_ALLOC(a);

  tok     = strchr(descr, '(');
  tok[0]  = '\0';
  operand = &tok[1];
  tok     = strchr(operand, ')');
  tok[0]  = '\0';

  a->action  = descr;
  a->operand = strtoul(operand, NULL, 0);

  return a;
}


rule_t*
get_rule(list_t *mnems, list_t *accesses, list_t *refs, list_t *taints)
{
  rule_t *r;
  list_t *l;

  CHECK_ALLOC(r);

  r->mnems    = mnems;
  r->accesses = accesses;
  r->refs     = refs;
  r->taints   = taints;

  r->is_predicated = 0;
  r->takes_addr    = 0;
  for(l = taints; l != NULL; l = l->next) {
    if(((taint_step_t*)l->data)->is_predicated) {
      r->is_predicated = 1;
    }
    if(((taint_step_t*)l->data)->takes_addr) {
      r->takes_addr = 1;
    }
  }

  return r;
}


edge_case_t*
get_edge_case(char *mnem, char *pred, char *action)
{
  edge_case_t *e;

  CHECK_ALLOC(e);

  e->mnem   = mnem;
  e->pred   = pred;
  e->action = get_action(action);

  if(!e->action) {
    free(e);
    return NULL;
  }

  return e;
}


access_t*
get_access(char *descr)
{
  int i;
  char *tok;
  access_t *a;

  CHECK_ALLOC(a);

  tok = descr;

  a->name   = NULL;
  a->type   = tok[0];
  a->size   = strtoul(&tok[1], &tok, 10);
  a->offset = 0;

  i = 0;
  memset(a->usage, '\0', sizeof(a->usage));
  while(isupper(*tok)) {
    a->usage[i++] = *tok++;
  }

  a->is_predicate = (*tok == 'p') ? 1 : 0;

  return a;
}


ref_t*
get_ref(char *name, char *descr)
{
  ref_t *r;

  r = get_access(descr);
  if(r) {
    r->name = name;
  }

  return r;
}


ref_t*
get_stack_ref(char *name, char *descr)
{
  char *tok;
  ref_t *r;

  r = get_ref(name, descr);

  tok = strchr(name, '-');
  if(!tok) tok = strchr(name, '+');

  if(!tok) {
    r->offset = 0;
  } else {
    r->offset = strtol(tok, NULL, 0);
  }

  r->name = "[stack]";

  return r;
}


taint_step_t*
get_taint_step_tmp(tmp_store_t *tmp)
{
  taint_step_t *t;

  CHECK_ALLOC(t);

  t->kind          = TAINT_STEP_KIND_TMP_STORE;
  t->tmp_store     = tmp;
  t->taint_store   = NULL;
  t->is_predicated = 0;
  t->takes_addr    = 0;

  return t;
}


taint_step_t*
get_taint_step_taint(taint_store_t *taint)
{
  taint_step_t *t;

  CHECK_ALLOC(t);

  t->kind          = TAINT_STEP_KIND_TAINT_STORE;
  t->tmp_store     = NULL;
  t->taint_store   = taint;
  t->is_predicated = !strcmp(taint->pred, "T") ? 0 : 1;
  t->takes_addr    = (t->taint_store->kind == TAINT_STORE_KIND_ADDROF) ? 1 : 0;

  return t;
}


tmp_store_t*
get_tmp_store(char *name, list_t *srcs)
{
  tmp_store_t *t;

  CHECK_ALLOC(t);

  t->name       = name;
  t->taint_srcs = srcs;

  return t;
}


taint_store_t*
get_taint_store(char *pred, taint_t *dst, char *assignment, list_t *srcs)
{
  taint_store_t *t;

  CHECK_ALLOC(t);

  t->kind       = TAINT_STORE_KIND_TAINT;
  t->pred       = pred;
  t->dst        = dst;
  t->assignment = assignment;
  t->srcs       = srcs;

  return t;
}


taint_store_t*
get_taint_store_addrof(char *pred, taint_t *dst, char *addrof)
{
  taint_store_t *t;

  CHECK_ALLOC(t);

  t->kind   = TAINT_STORE_KIND_ADDROF;
  t->pred   = pred;
  t->dst    = dst;
  t->addrof = strtoul(&addrof[1], NULL, 10); /* Drop @ symbol and parse operand number */

  return t;
}


taint_store_t*
get_taint_store_immediate(char *pred, char *action)
{
  taint_store_t *t;

  CHECK_ALLOC(t);

  t->kind   = TAINT_STORE_KIND_IMMEDIATE;
  t->pred   = pred;
  t->action = get_action(action);

  if(!t->action) {
    free(t);
    return NULL;
  }

  return t;
}


taint_store_t*
get_taint_store_tmp(char *pred, taint_t *dst, char *assignment, char *tmpvar)
{
  taint_store_t *t;

  CHECK_ALLOC(t);

  t->kind       = TAINT_STORE_KIND_TMPSRC;
  t->pred       = pred;
  t->dst        = dst;
  t->assignment = assignment;
  t->tmpvar     = tmpvar;

  return t;
}


taint_t *
get_taint(char *descr, taint_kind_t kind)
{
  char *tok;
  unsigned short end;
  taint_t *t;

  CHECK_ALLOC(t);

  t->kind    = kind;
  t->operand = (unsigned short)((int)descr[0] - '0');

  if(kind == TAINT_KIND_MODE_DEFINED) {
    /* Taint format <op>[<start>:<end>], where <start> and <end> type
     * is bit, byte, or word, as defined by mode */
    t->start = strtoul(&descr[2], NULL, 10);
    tok = strchr(descr, ':');
    end = strtoul(++tok, NULL, 10);
    t->size = end - t->start;
  } else if(kind == TAINT_KIND_BIT) {
    /* Taint format <op>.<bit> */
    t->start = strtoul(&descr[2], NULL, 10);
    t->size  = 1;
  }

  return t;
}

