#ifndef SMUDGE_IR_H
#define SMUDGE_IR_H

#define RESERVED_NAME_STACK	"[stack]"

typedef struct list {
  void        *data;
  struct list *next;
} list_t;

typedef enum {
  TAINT_MODE_BIT,
  TAINT_MODE_BYTE,
  TAINT_MODE_WORD,
  TAINT_MODE_INVALID
} taint_mode_t;

typedef enum {
  TAINT_KIND_BIT,
  TAINT_KIND_MODE_DEFINED,
  TAINT_KIND_INVALID
} taint_kind_t;

typedef enum {
  TAINT_STEP_KIND_TMP_STORE,
  TAINT_STEP_KIND_TAINT_STORE,
  TAINT_STEP_KIND_INVALID
} taint_step_kind_t;

typedef enum {
  TAINT_STORE_KIND_TAINT,
  TAINT_STORE_KIND_ADDROF,
  TAINT_STORE_KIND_IMMEDIATE,
  TAINT_STORE_KIND_TMPSRC,
  TAINT_STORE_KIND_INVALID
} taint_store_kind_t;

typedef struct {
  char     *action;
  unsigned  operand;
} action_t;

typedef struct {
  list_t *mnems;	/* list of char*        */
  list_t *accesses;	/* list of access_t     */
  list_t *refs;		/* list of ref_t        */
  list_t *taints;	/* list of taint_step_t */
  int     is_predicated;
  int     takes_addr;
} rule_t;

typedef struct {
  char     *mnem;
  char     *pred;
  action_t *action;
} edge_case_t;

typedef struct {
  char           *name;
  char            type;
  char            usage[8];
  int             offset;
  unsigned short  size;
  unsigned short  is_predicate;
} access_t;

typedef access_t ref_t;

typedef struct {
  taint_kind_t   kind;
  unsigned short operand;
  unsigned short start;
  unsigned short size;
} taint_t;

typedef struct {
  char   *name;
  list_t *taint_srcs;		/* list of taint_t */
} tmp_store_t;

typedef struct {
  taint_store_kind_t  kind;
  char               *pred;
  taint_t            *dst;
  char               *assignment;
  list_t             *srcs;	/* list of taint_t */
  unsigned short      addrof;
  action_t           *action;
  char               *tmpvar;
} taint_store_t;

typedef struct {
  taint_step_kind_t  kind;
  tmp_store_t       *tmp_store;
  taint_store_t     *taint_store;
  int                is_predicated;
  int                takes_addr;
} taint_step_t;

typedef struct {
  taint_mode_t  mode;
  list_t       *rules;
  list_t       *edge_cases;
} arch_t;

#endif

