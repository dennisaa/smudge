#include <stdio.h>

#include "smudge_ir.h"
#include "smudge.tab.h"


void
emit_mnem(char *m)
{
  printf("%s", m);
}


void
emit_access(access_t *a)
{
  if(a->name) printf("%s.", a->name);
  printf("%c%hu%s", a->type, a->size, a->usage);
  if(a->is_predicate) printf("p");
}


void
emit_ref(ref_t *r)
{
  emit_access(r);
}


void
emit_taint(taint_t *t)
{
  switch(t->kind) {
  case TAINT_KIND_BIT:
    printf("%hu.%hu", t->operand, t->start);
    break;
  case TAINT_KIND_MODE_DEFINED:
    printf("%hu[%hu:%hu]", t->operand, t->start, t->start+t->size);
    break;
  default:
    fprintf(stderr, "Warning: invalid taint operand\n");
    break;
  }
}


void
emit_taint_src_list(list_t *l)
{
  int i;

  i = 0;
  while(l) {
    if(i++) printf(" | ");
    emit_taint((taint_t*)l->data);
    l = l->next;
  }
}


void
emit_tmp_store(tmp_store_t *t)
{
  int i;

  printf("\t$%s = ", t->name);
  emit_taint_src_list(t->taint_srcs);
  printf("\n");
}


void
emit_taint_store(taint_store_t *t)
{
  printf("\t");
  switch(t->kind) {
  case TAINT_STORE_KIND_TAINT:
    printf("if %s then ", t->pred);
    emit_taint(t->dst);
    printf(" %s ", t->assignment);
    emit_taint_src_list(t->srcs);
    printf("\n");
    break;
  case TAINT_STORE_KIND_ADDROF:
    printf("if %s then ", t->pred);
    emit_taint(t->dst);
    printf(" = @%hu\n", t->addrof);
    break;
  case TAINT_STORE_KIND_IMMEDIATE:
    printf("if %s then ", t->pred);
    printf("%s(%u)\n", t->action->action, t->action->operand);
    break;
  case TAINT_STORE_KIND_TMPSRC:
    printf("if %s then ", t->pred);
    emit_taint(t->dst);
    printf(" %s %s\n", t->assignment, t->tmpvar);
    break;
  default:
    fprintf(stderr, "Warning: invalid taint store\n");
    break;
  }
}


void
emit_taint_step(taint_step_t *t)
{
  switch(t->kind) {
  case TAINT_STEP_KIND_TMP_STORE:
    emit_tmp_store(t->tmp_store);
    break;
  case TAINT_STEP_KIND_TAINT_STORE:
    emit_taint_store(t->taint_store);
    break;
  default:
    fprintf(stderr, "Warning: empty taint step\n");
    break;
  }
}


void
emit_rule(rule_t *r)
{
  list_t *l;

  printf("%srule '", r->is_predicated ? "predicated " : "");
  for(l = r->mnems; l != NULL; l = l->next) {
    emit_mnem((char*)l->data);
  }
  printf("' ");

  for(l = r->accesses; l != NULL; l = l->next) {
    emit_access((access_t*)l->data);
  }

  printf(" ( ");
  for(l = r->refs; l != NULL; l = l->next) {
    emit_ref((ref_t*)l->data);
    printf(" ");
  }
  printf("):");

  printf("\n");
  for(l = r->taints; l != NULL; l = l->next) {
    emit_taint_step((taint_step_t*)l->data);
  }
}


void
emit_edge_case(edge_case_t *e)
{
  printf("edge case '%s': if %s then %s(%hu)\n", 
         e->mnem, e->pred, e->action->action, e->action->operand);
}


int
parse_arch()
{
  int ret;
  arch_t *arch;
  list_t *l;

  ret = yyparse(&arch);
  if(ret) {
    return -1;
  }

  printf("Parse OK\n");

  printf("Mode: %d\n", (int)arch->mode);

  for(l = arch->rules; l != NULL; l = l->next) {
    emit_rule((rule_t*)l->data);
  }

  for(l = arch->edge_cases; l != NULL; l = l->next) {
    emit_edge_case((edge_case_t*)l->data);
  }

  return 0;
}


int
main(int argc, char *argv[])
{
  if(parse_arch() < 0) {
    return 1;
  }

  return 0;
}

