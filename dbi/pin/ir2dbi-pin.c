/*
 * Emit taint transfer functions for Pin.
 *
 * Predicates are not explicitly handled; it is left up to Pin to conditionally 
 * instrument predicated instructions.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "smudge_ir.h"
#include "smudge.tab.h"


void
emit_taint_callback_name(char *ins_name, list_t *accesses)
{
  int i;
  list_t *l;

  printf("taint_%s", ins_name);

  i = 0;
  for(l = accesses; l != NULL; l = l->next) {
    if(!i++) printf("_");
    printf("%c%hu", ((access_t*)l->data)->type, ((access_t*)l->data)->size);
  }
}


void
emit_implicit_operand_name(char *name)
{
  unsigned i;

  if(!strcmp(name, "[stack]")) printf("STACK_PTR");
  else {
    for(i = 0; i < strlen(name); i++) printf("%c", toupper(name[i]));
  }
}


void
emit_taint_callback_parameter(access_t *a, int param_num, int takes_addr)
{
  switch(a->type) {
  case 'r':
    printf("UINT32");
    break;
  case 'm':
  case 's':
    printf("ADDRINT");
    break;
  case 'i':
    printf("UINT64");
    break;
  default:
    printf("void*");
    break;
  }

  printf(" op%u", param_num);

  if(takes_addr && a->type == 'm') {
    printf(", UINT32 op%u_base" , param_num);
    printf(", UINT32 op%u_index", param_num);
  }
}


unsigned
get_list_len(list_t *l)
{
  list_t *m;
  unsigned len;

  for(m = l, len = 0; m != NULL; m = m->next, len++) ;

  return len;
}


access_t*
get_access_by_index(list_t *accesses, list_t *refs, unsigned i)
{
  list_t *l;

         for(l = accesses; i > 0 && l != NULL; l = l->next, i--) ;
  if(!l) for(l = refs;     i > 0 && l != NULL; l = l->next, i--) ;

  return l ? (access_t*)l->data : NULL;
}


void
emit_taint_src(taint_t *t, list_t *accesses, list_t *refs)
{
  access_t *a;

  a = get_access_by_index(accesses, refs, t->operand);
  if(!a) {
    fprintf(stderr, "Warning (1): access index '%u' out of bounds\n", t->operand);
    return;
  }

  if(a->type == 'r') {
    if(t->size == 1) {
      printf("shadow_cpu_get_color(op%u, %u)", t->operand, t->start);
    } else {
      printf("shadow_cpu_get_color(op%u, %u, %u)", t->operand, t->start, t->size);
    }
  } else {
    if(t->size == 1) {
      printf("shadow_mem_get_color(op%u+%u%+d)", t->operand, t->start, a->offset);
    } else {
      printf("shadow_mem_get_color(op%u+%u%+d, %u)", t->operand, t->start, a->offset, t->size);
    }
  }
}


void
emit_taint_src_list(list_t *srcs, list_t *accesses, list_t *refs, 
                    unsigned op_size, unsigned srcs_len, int *step_count)
{
  int i;
  char *merge_func, *var_type;
  list_t *l;

  if(op_size == 1) {
    /* For 1-byte operands, pair-wise merging is equivalent to set-wise merging. */
    var_type   = "const color_set_t*";
    merge_func = "get_merged_color_set_from_stash";
  } else {
    var_type = "std::vector<const color_set_t*>";
    if(srcs_len == 2) {
      /* Merge the taint for both sources by combining src0[0] with src1[0],
       * src0[1] with src1[1], and so on. */
      merge_func = "get_merged_color_set_pairs_from_stash";
    } else {
      /* Same as above, but support more than two source operands. E.g. merge
       * src0[0], src1[0], src2[0], ... */
      merge_func = "get_merged_color_set_tuples_from_stash";
    }
  }

  /* if(srcs_len == 1) we can directly assign the single color_set_t*,
   * no need to merge anything. Use vector format only if needed. */
  if(srcs_len == 1) {
    emit_taint_src((taint_t*)srcs->data, accesses, refs);
  } else if(srcs_len == 2) {
    printf("%s(", merge_func);

    i = 0;
    for(l = srcs; l != NULL; l = l->next) {
      if(i++) printf(", ");
      emit_taint_src((taint_t*)l->data, accesses, refs);
    }

    printf(")");
  } else if(srcs_len > 2) {
    printf("%s((", merge_func);

    i = 0;
    for(l = srcs; l != NULL; l = l->next) {
      if(i++) printf(", ");
      printf("taint_srcs_%d.push_back(", (*step_count));
      emit_taint_src((taint_t*)l->data, accesses, refs);
      printf(")");
    }

    printf(", taint_srcs_%d))", (*step_count));
  }
}


void
emit_tmp_store(tmp_store_t *t, list_t *accesses, list_t *refs, int *step_count)
{
  unsigned op_size, srcs_len;
  char *var_type;
  list_t *l;

  /* NOTE: this assumes that all operands in the list have the same size */
  op_size  = ((taint_t*)t->taint_srcs->data)->size;
  srcs_len = get_list_len(t->taint_srcs);

  if(op_size == 1) var_type = "const color_set_t*";
  else             var_type = "std::vector<const color_set_t*>";

  if(srcs_len > 2) {
    printf("\tstd::vector<%s> taint_srcs_%d;\n"
           "\ttaint_srcs_%d.reserve(%u);\n", var_type, (*step_count), (*step_count), srcs_len);
  }

  printf("\t%s %s = ", var_type, t->name);
  emit_taint_src_list(t->taint_srcs, accesses, refs, op_size, srcs_len, step_count);
  printf(";\n");
}


void
emit_taint_store_taint(char *pred, taint_t *dst, char *assignment, list_t *srcs, 
                       list_t *accesses, list_t *refs, int *step_count)
{
  int is_merge, is_congruent, merge_src_list;
  unsigned op_size, srcs_len;
  char *var_type;
  access_t *a;

  /* NOTE: this assumes that all operands have the same size as dst */
  op_size        = dst->size;
  srcs_len       = get_list_len(srcs);
  is_merge       = strchr(assignment, '|') ? 1 : 0;
  is_congruent   = strchr(assignment, '~') ? 1 : 0;
  merge_src_list = is_congruent && (srcs_len > 1 || op_size > 1);

  a = get_access_by_index(accesses, refs, dst->operand);
  if(!a) {
    fprintf(stderr, "Warning (2): access index '%u' out of bounds\n", dst->operand);
    return;
  }

  if(op_size == 1) var_type = "const color_set_t*";
  else             var_type = "std::vector<const color_set_t*>";

  if(srcs_len > 2) {
    printf("\tstd::vector<%s> taint_srcs_%d;\n"
           "\ttaint_srcs_%d.reserve(%u);\n", var_type, (*step_count), (*step_count), srcs_len);
  }

  printf("\t");
  if(is_congruent && op_size == 1) printf("/* flag */ ");

  if(a->type == 'r') {
    if(is_merge) {
      printf("shadow_cpu_merge_color(op%u, %u, %u, ",
             dst->operand, dst->start, dst->size);
      if(merge_src_list) printf("get_merged_color_set_from_stash(");
      emit_taint_src_list(srcs, accesses, refs, op_size, srcs_len, step_count);
      if(merge_src_list) printf(")");
      printf(");");
    } else {
      printf("__shadow_cpu_set_color(op%u, %u, %u, ", 
             dst->operand, dst->start, dst->size);
      emit_taint_src_list(srcs, accesses, refs, op_size, srcs_len, step_count);
      printf(");");
    }
  } else {
    if(is_merge) {
      printf("shadow_mem_merge_color(op%u+%u%+d, %u, ",
             dst->operand, dst->start, a->offset, dst->size);
      if(merge_src_list) printf("get_merged_color_set_from_stash(");
      emit_taint_src_list(srcs, accesses, refs, op_size, srcs_len, step_count);
      if(merge_src_list) printf(")");
      printf("));");
    } else {
      printf("__shadow_mem_set_color(op%u+%u%+d, %u, ", 
             dst->operand, dst->start, a->offset, dst->size);
      emit_taint_src_list(srcs, accesses, refs, op_size, srcs_len, step_count);
      printf(");");
    }
  }

  printf("\n");
}


void
emit_taint_store_addrof(char *pred, taint_t *dst, unsigned addrof, 
                        list_t *accesses, list_t *refs, int *step_count)
{
  printf("\t__shadow_cpu_set_color(op%u, 0, %u, get_merged_color_set_from_stash("
         "shadow_cpu_get_color(op%u_base, 0, %u), "
         "shadow_cpu_get_color(op%u_index, 0, %u)));\n",
         dst->operand, dst->size, addrof, dst->size, addrof, dst->size);
}


void
emit_taint_store_immediate(char *pred, action_t *action, 
                           list_t *accesses, list_t *refs, int *step_count)
{
  access_t *a;

  a = get_access_by_index(accesses, refs, action->operand);
  if(!a) {
    fprintf(stderr, "Warning (3): access index '%u' out of bounds\n", action->operand);
    return;
  }

  if(a->type == 'r') {
    printf("\tshadow_cpu_%s(op%u, %u);\n", action->action, action->operand, a->size);
  } else {
    printf("\tshadow_mem_%s(op%u, %u);\n", action->action, action->operand, a->size);
  }
}


void
emit_taint_store_tmp(char *pred, taint_t *dst, char *assignment, char *tmpvar, 
                     list_t *accesses, list_t *refs, int *step_count)
{
  int is_merge, is_congruent;
  access_t *a;

  is_merge     = strchr(assignment, '|') ? 1 : 0;
  is_congruent = strchr(assignment, '~') ? 1 : 0;

  a = get_access_by_index(accesses, refs, dst->operand);
  if(!a) {
    fprintf(stderr, "Warning (4): access index '%u' out of bounds\n", dst->operand);
    return;
  }

  printf("\t");
  if(is_congruent && dst->size == 1) printf("/* flag */ ");

  if(a->type == 'r') {
    if(is_merge) {
      printf("shadow_cpu_merge_color(op%u, %u, %u, %s);",
             dst->operand, dst->start, dst->size, tmpvar);
    } else {
      printf("__shadow_cpu_set_color(op%u, %u, %u, %s);", 
             dst->operand, dst->start, dst->size, tmpvar);
    }
  } else {
    if(is_merge) {
      printf("shadow_mem_merge_color(op%u+%u%+d, %u, %s);",
             dst->operand, dst->start, a->offset, dst->size, tmpvar);
    } else {
      printf("__shadow_mem_set_color(op%u+%u%+d, %u, %s);", 
             dst->operand, dst->start, a->offset, dst->size, tmpvar);
    }
  }

  printf("\n");
}


void
emit_taint_store(taint_store_t *t, list_t *accesses, list_t *refs, int *step_count)
{
  switch(t->kind) {
  case TAINT_STORE_KIND_TAINT:
    emit_taint_store_taint(t->pred, t->dst, t->assignment, t->srcs, accesses, refs, step_count);
    break;
  case TAINT_STORE_KIND_ADDROF:
    emit_taint_store_addrof(t->pred, t->dst, t->addrof, accesses, refs, step_count);
    break;
  case TAINT_STORE_KIND_IMMEDIATE:
    emit_taint_store_immediate(t->pred, t->action, accesses, refs, step_count);
    break;
  case TAINT_STORE_KIND_TMPSRC:
    emit_taint_store_tmp(t->pred, t->dst, t->assignment, t->tmpvar, accesses, refs, step_count);
    break;
  default:
    fprintf(stderr, "Warning: skipping invalid taint store\n");
    break;
  }
}


void
emit_taint_step(taint_step_t *t, list_t *accesses, list_t *refs, int *step_count)
{
  switch(t->kind) {
  case TAINT_STEP_KIND_TMP_STORE:
    emit_tmp_store(t->tmp_store, accesses, refs, step_count);
    (*step_count)++;
    break;
  case TAINT_STEP_KIND_TAINT_STORE:
    emit_taint_store(t->taint_store, accesses, refs, step_count);
    (*step_count)++;
    break;
  default:
    fprintf(stderr, "Warning: skipping invalid taint step\n");
    break;
  }
}


void
emit_taint_callback(rule_t *r)
{
  int i;
  char *ins_name;
  list_t *l;

  for(l = r->mnems; l != NULL; l = l->next) ins_name = (char*)l->data;

  printf("void ");
  emit_taint_callback_name(ins_name, r->accesses);

  printf("(");
  i = 0;
  for(l = r->accesses; l != NULL; l = l->next) {
    if(i) printf(", ");
    emit_taint_callback_parameter((access_t*)l->data, i++, r->takes_addr);
  }
  for(l = r->refs; l != NULL; l = l->next) {
    if(i) printf(", ");
    emit_taint_callback_parameter((ref_t*)l->data, i++, r->takes_addr);
  }
  printf(")\n");

  printf("{\n");

  printf("\tif(smudge_verbose) fprintf(stderr, \"Running taint propagation hook '");
  emit_taint_callback_name(ins_name, r->accesses);
  printf("'\\n\");\n");

  i = 0;
  for(l = r->taints; l != NULL; l = l->next) {
    emit_taint_step((taint_step_t*)l->data, r->accesses, r->refs, &i);
  }

  printf("}\n\n\n");
}


void
emit_header()
{
  printf("/*\n"
         " * This file was automatically generated by the Smudge Pin backend.\n"
         " * To use this file, copy it to the lib directory and run make to build\n"
         " * the Pin DTA library.\n"
         " */\n\n");

  printf("#include <stdio.h>\n"
         "#include <stdint.h>\n"
         "#include <string>\n"
         "#include <vector>\n\n"
         "#include \"shadow.h\"\n"
         "#include \"taint.h\"\n"
         "#include \"util.h\"\n"
         "#include \"smudge-pin.h\"\n\n"
         "#if !UNIT_TEST\n"
         "#include \"pin.H\"\n"
         "#endif\n\n\n");
}


void
emit_instrumentation_header()
{
  printf("#if !UNIT_TEST\n");
  printf("void\n"
         "trace_insert_taint_propagation_hooks(TRACE trace, VOID *arg)\n"
         "{\n"
         "\tunsigned i, start;\n"
         "\tstd::vector<unsigned> op_indices;\n\n"
         "\tPIN_SetSyntaxIntel();\n\n" 	
         "\tfor(BBL bbl = TRACE_BblHead(trace); BBL_Valid(bbl); bbl = BBL_Next(bbl)) {\n"
         "\t\tfor(INS ins = BBL_InsHead(bbl); INS_Valid(ins); ins = INS_Next(ins)) {\n"
	 "\t\t\tstd::string disasm = INS_Disassemble(ins);\n\n");
}


void
emit_ins_operand_check(list_t *l, unsigned i, const char *label_next)
{
  char *op_kind;

  op_kind = "?";
  /* XXX NOTE: This works for both accesses and refs because smudge_ir.h
   *     typedefs ref_t as access_t */
  switch(((access_t*)l->data)->type) {
  case 'r':
    op_kind = "Reg";
    break;
  case 'm':
    op_kind = "Memory";
    break;
  case 'i':
    op_kind = "Immediate";
    break;
  case 's':
    op_kind = "Reg";
    break;
  default:
    fprintf(stderr, "Warning: unknown operand type '%c'\n", ((access_t*)l->data)->type);
    break;
  }
  printf("\t\t\t\tfor(i = start; i < INS_OperandCount(ins); i++) {\n"
         "\t\t\t\t\tif(INS_OperandIs%s(ins, i) && (INS_OperandWidth(ins, i) == %u)) {\n"
         "\t\t\t\t\t\top_indices.push_back(i);\n"
         "\t\t\t\t\t\tstart = i+1;\n"
         "\t\t\t\t\t\tbreak;\n"
         "\t\t\t\t\t}\n"
         "\t\t\t\t}\n"
         "\t\t\t\tif(i == INS_OperandCount(ins)) {\n"
         "\t\t\t\t\tgoto %s;\n"
         "\t\t\t\t}\n\n",
         op_kind, 8*((access_t*)l->data)->size, label_next ? label_next : "not_found");
}


char*
build_ins_descr(char *ins_name, list_t *accesses)
{
  char *ins_descr;
  list_t *l;

  if(!ins_name) {
    ins_descr = (char*)malloc(10);
    strcpy(ins_descr, "not_found");
    return ins_descr;
  }

  ins_descr = (char*)malloc(strlen(ins_name)+64);
  ins_descr[0] = '\0';

  sprintf(ins_descr, "%s", ins_name);
  if(accesses) {
    sprintf(&ins_descr[strlen(ins_descr)], "%c", '_');
  }

  for(l = accesses; l != NULL; l = l->next) {
    sprintf(&ins_descr[strlen(ins_descr)], "%c%hu", 
            ((access_t*)l->data)->type, ((access_t*)l->data)->size);
  }

  return ins_descr;
}


void
emit_ins_instrumentation(rule_t *r, rule_t *r_next)
{
  char *ins_name, *ins_name_next, *ins_descr, *ins_descr_next;
  unsigned i, nops_explicit, nops_implicit;
  list_t *l;

  nops_explicit = 0;
  nops_implicit = 0;
  for(l = r->accesses; l != NULL; l = l->next) nops_explicit++;
  for(l = r->refs;     l != NULL; l = l->next) nops_implicit++;
  for(l = r->mnems;    l != NULL; l = l->next) ins_name = (char*)l->data;

  if(r_next) {
    for(l = r_next->mnems; l != NULL; l = l->next) ins_name_next = (char*)l->data;
  } else {
    ins_name_next = NULL;
  }

  ins_descr      = build_ins_descr(ins_name, r->accesses);
  ins_descr_next = build_ins_descr(ins_name_next, r_next ? r_next->accesses : NULL);
  printf("%s:\n", ins_descr);

  printf("\t\t\tif(disasm.rfind(\"%s \", 0) == 0) {\n", ins_name);
  printf("\t\t\t\tif(smudge_verbose) fprintf(stderr, \"0x%%lx: Comparing operands for '%%s' to %s\\n\", INS_Address(ins), disasm.c_str());\n\n", ins_descr);
  printf("\t\t\t\tstart = 0;\n"
         "\t\t\t\top_indices.clear();\n");

  i = 0;
  for(l = r->accesses; l != NULL; l = l->next, i++) {
    emit_ins_operand_check(l, i, ins_descr_next);
  }
  for(l = r->refs; l != NULL; l = l->next, i++) {
    emit_ins_operand_check(l, i, ins_descr_next);
  }

  printf("\t\t\t\tif(op_indices.size() != %u) goto %s;\n", i, ins_descr_next ? ins_descr_next : "not_found");
  printf("\t\t\t\t%s(ins, IPOINT_BEFORE, AFUNPTR(", 
         r->is_predicated ? "INS_InsertPredicatedCall" : "INS_InsertCall");
  emit_taint_callback_name(ins_name, r->accesses);
  printf("), \n\t\t\t\t\tIARG_CALL_ORDER, CALL_ORDER_FIRST, ");
  for(l = r->accesses, i = 0; l != NULL; l = l->next, i++) {
    switch(((access_t*)l->data)->type) {
    case 'r':
      printf("\n\t\t\t\t\tIARG_UINT32, INS_OperandReg(ins, op_indices[%u]), ", i);
      break;
    case 'm':
      printf("\n\t\t\t\t\tIARG_MEMORYOP_EA, INS_MemoryOpIndex(ins, op_indices[%u]), ", i);
      if(r->takes_addr) {
        printf("\n\t\t\t\t\tIARG_UINT32, INS_OperandMemoryBaseReg(ins, INS_MemoryOpIndex(ins, op_indices[%u])), " , i);
        printf("\n\t\t\t\t\tIARG_UINT32, INS_OperandMemoryIndexReg(ins, INS_MemoryOpIndex(ins, op_indices[%u])), ", i);
      }
      break;
    case 'i':
      printf("\n\t\t\t\t\tIARG_UINT64, INS_OperandImmediate(ins, op_indices[%u]), ", i);
      break;
    case 's':
      /* Should never appear as an explicit operand, handled below with implicit operands */
      break;
    default:
      break;
    }
  }
  for(l = r->refs; l != NULL; l = l->next) {
    if(!strcmp(((ref_t*)l->data)->name, "[stack]")) {
      printf("\n\t\t\t\t\tIARG_REG_VALUE, LEVEL_BASE::REG::REG_STACK_PTR, ");
    } else {
      printf("\n\t\t\t\t\tIARG_UINT32, LEVEL_BASE::REG::REG_");
      emit_implicit_operand_name(((ref_t*)l->data)->name);
      printf(", ");
    }
  }
  printf("\n\t\t\t\t\tIARG_END);\n"
         "\t\t\t\tgoto found;\n"
         "\t\t\t}\n");

  free(ins_descr);
  free(ins_descr_next);
}


void
emit_instrumentation_footer()
{
  printf("\n\t\t\tgoto not_found;\n\n"
         "found:\n"
         "\t\t\tif(smudge_verbose) fprintf(stderr, \"0x%%lx: Inserting taint propagation hook for '%%s'\\n\", INS_Address(ins), disasm.c_str());\n"
         "\t\t\tcontinue;\n"
         "\n"
         "not_found:\n"
         "\t\t\tif(smudge_verbose) fprintf(stderr, \"0x%%lx: Warning: Not instrumenting unknown instruction '%%s'\\n\", INS_Address(ins), disasm.c_str());\n"
         "\t\t\tcontinue;\n"
         "\t\t}\n"
         "\t}\n");

  printf("}\n"
         "#endif /* !UNIT_TEST */\n");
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

  if(arch->mode != TAINT_MODE_BYTE) {
    fprintf(stderr, "Unsupported taint mode\n");
    return -1;
  }

  emit_header();

  for(l = arch->rules; l != NULL; l = l->next) {
    emit_taint_callback((rule_t*)l->data);
  }

  emit_instrumentation_header();
  for(l = arch->rules; l != NULL; l = l->next) {
    // TODO: emit special instrumentation for edge cases, i.e. if xor op 0 === op 1 then call taint_clear
    emit_ins_instrumentation((rule_t*)l->data, l->next ? (rule_t*)l->next->data : NULL);
  }
  emit_instrumentation_footer();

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

