/* A Bison parser, made by GNU Bison 3.7.5.  */

/* Bison implementation for Yacc-like parsers in C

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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30705

/* Bison version string.  */
#define YYBISON_VERSION "3.7.5"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "smudge.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#line 78 "smudge.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "smudge.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_MODE = 3,                       /* MODE  */
  YYSYMBOL_NAME = 4,                       /* NAME  */
  YYSYMBOL_STACK_REF = 5,                  /* STACK_REF  */
  YYSYMBOL_NUMBER = 6,                     /* NUMBER  */
  YYSYMBOL_ACCESS = 7,                     /* ACCESS  */
  YYSYMBOL_TMP = 8,                        /* TMP  */
  YYSYMBOL_TAINT = 9,                      /* TAINT  */
  YYSYMBOL_BIT_TAINT = 10,                 /* BIT_TAINT  */
  YYSYMBOL_PREDICATE = 11,                 /* PREDICATE  */
  YYSYMBOL_EDGE_CASE = 12,                 /* EDGE_CASE  */
  YYSYMBOL_ADDR_OF = 13,                   /* ADDR_OF  */
  YYSYMBOL_ACTION = 14,                    /* ACTION  */
  YYSYMBOL_NONE = 15,                      /* NONE  */
  YYSYMBOL_LPAREN = 16,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 17,                    /* RPAREN  */
  YYSYMBOL_LBRACE = 18,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 19,                    /* RBRACE  */
  YYSYMBOL_DOT = 20,                       /* DOT  */
  YYSYMBOL_COMMA = 21,                     /* COMMA  */
  YYSYMBOL_COLON = 22,                     /* COLON  */
  YYSYMBOL_EQ = 23,                        /* EQ  */
  YYSYMBOL_OR = 24,                        /* OR  */
  YYSYMBOL_CONGR = 25,                     /* CONGR  */
  YYSYMBOL_OR_EQ = 26,                     /* OR_EQ  */
  YYSYMBOL_OR_CONGR = 27,                  /* OR_CONGR  */
  YYSYMBOL_YYACCEPT = 28,                  /* $accept  */
  YYSYMBOL_architecture = 29,              /* architecture  */
  YYSYMBOL_mode = 30,                      /* mode  */
  YYSYMBOL_rule_set = 31,                  /* rule_set  */
  YYSYMBOL_edge_set = 32,                  /* edge_set  */
  YYSYMBOL_rule = 33,                      /* rule  */
  YYSYMBOL_edge_case = 34,                 /* edge_case  */
  YYSYMBOL_mnem_list = 35,                 /* mnem_list  */
  YYSYMBOL_access_list = 36,               /* access_list  */
  YYSYMBOL_ref_list = 37,                  /* ref_list  */
  YYSYMBOL_access = 38,                    /* access  */
  YYSYMBOL_ref = 39,                       /* ref  */
  YYSYMBOL_taint_list = 40,                /* taint_list  */
  YYSYMBOL_taint_step = 41,                /* taint_step  */
  YYSYMBOL_tmp_store = 42,                 /* tmp_store  */
  YYSYMBOL_taint_store = 43,               /* taint_store  */
  YYSYMBOL_taint_dst = 44,                 /* taint_dst  */
  YYSYMBOL_assignment = 45,                /* assignment  */
  YYSYMBOL_taint_src_list = 46,            /* taint_src_list  */
  YYSYMBOL_taint_src = 47,                 /* taint_src  */
  YYSYMBOL_taint = 48                      /* taint  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

#if defined __GNUC__ && ! defined __ICC && 407 <= __GNUC__ * 100 + __GNUC_MINOR__
/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                            \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  4
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   78

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  28
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  21
/* YYNRULES -- Number of rules.  */
#define YYNRULES  41
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  73

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   282


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27
};

#if YYDEBUG
  /* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint8 yyrline[] =
{
       0,    84,    84,    88,    92,    94,    96,   100,   102,   104,
     108,   110,   112,   116,   120,   122,   126,   128,   132,   134,
     138,   141,   143,   147,   149,   153,   155,   159,   163,   165,
     167,   169,   173,   177,   179,   181,   183,   187,   189,   193,
     197,   199
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "MODE", "NAME",
  "STACK_REF", "NUMBER", "ACCESS", "TMP", "TAINT", "BIT_TAINT",
  "PREDICATE", "EDGE_CASE", "ADDR_OF", "ACTION", "NONE", "LPAREN",
  "RPAREN", "LBRACE", "RBRACE", "DOT", "COMMA", "COLON", "EQ", "OR",
  "CONGR", "OR_EQ", "OR_CONGR", "$accept", "architecture", "mode",
  "rule_set", "edge_set", "rule", "edge_case", "mnem_list", "access_list",
  "ref_list", "access", "ref", "taint_list", "taint_step", "tmp_store",
  "taint_store", "taint_dst", "assignment", "taint_src_list", "taint_src",
  "taint", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#ifdef YYPRINT
/* YYTOKNUM[NUM] -- (External) token number corresponding to the
   (internal) symbol number NUM (which must be that of a token).  */
static const yytype_int16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282
};
#endif

#define YYPACT_NINF (-43)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

  /* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
     STATE-NUM.  */
static const yytype_int8 yypact[] =
{
       2,   -43,    28,    19,   -43,   -43,   -43,     4,   -43,    -3,
       8,   -43,    24,   -43,   -43,   -43,   -43,     6,    -1,   -43,
      30,   -43,    31,    32,   -14,   -43,     6,    34,   -43,    29,
      46,    47,    37,     6,    23,    33,    17,     1,   -43,   -43,
     -43,   -43,   -43,   -43,    34,   -43,    39,    40,   -43,   -43,
     -43,    12,   -43,   -43,   -43,    13,    34,    35,   -43,   -43,
      45,   -43,   -43,   -43,    38,   -43,    14,    40,   -43,   -43,
      35,   -43,   -43
};

  /* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
     Performed when YYTABLE does not specify something else to do.  Zero
     means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     3,     0,     0,     1,    15,     6,     0,     5,     0,
       0,     9,     2,     4,     8,    14,    20,     0,     0,    17,
       0,     7,     0,     0,     0,    19,     0,     0,    16,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    24,    25,
      26,    13,    21,    22,     0,    18,     0,     0,    40,    41,
      30,     0,    32,    11,    23,     0,     0,    27,    38,    39,
      33,    34,    35,    36,     0,    12,     0,     0,    29,    31,
      28,    10,    37
};

  /* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -43,   -43,   -43,   -43,   -43,    53,    49,   -43,   -43,    36,
      48,    41,   -42,   -37,   -43,   -43,   -43,   -43,     0,    -4,
      42
};

  /* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     2,     3,     7,    12,     8,    14,     9,    18,    24,
      19,    25,    37,    38,    39,    40,    51,    64,    57,    58,
      59
};

  /* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
     positive, shift that token.  If negative, reduce the rule whose
     number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      54,    15,    55,    32,    16,     1,    16,    33,     5,    35,
      22,    23,    36,    17,    66,    26,    10,    27,    54,    11,
      53,    35,    35,     5,    36,    36,    48,    49,     4,    54,
      20,    50,    65,    71,     6,    60,    10,    61,    62,    63,
      46,    29,    35,    41,    33,    36,    69,    48,    49,    48,
      49,    30,    31,    42,    43,    44,    47,    56,    68,    67,
      13,    21,    34,    72,    70,     0,    28,     0,     0,     0,
       0,     0,     0,     0,    45,     0,     0,     0,    52
};

static const yytype_int8 yycheck[] =
{
      37,     4,    44,    17,     7,     3,     7,    21,     4,     8,
       4,     5,    11,    16,    56,    16,    12,    18,    55,    15,
      19,     8,     8,     4,    11,    11,     9,    10,     0,    66,
      22,    14,    19,    19,    15,    23,    12,    25,    26,    27,
      17,    11,     8,    14,    21,    11,     8,     9,    10,     9,
      10,    20,    20,     7,     7,    18,    23,    18,    13,    24,
       7,    12,    26,    67,    64,    -1,    18,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    33,    -1,    -1,    -1,    36
};

  /* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
     symbol of state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,    29,    30,     0,     4,    15,    31,    33,    35,
      12,    15,    32,    33,    34,     4,     7,    16,    36,    38,
      22,    34,     4,     5,    37,    39,    16,    18,    38,    11,
      20,    20,    17,    21,    37,     8,    11,    40,    41,    42,
      43,    14,     7,     7,    18,    39,    17,    23,     9,    10,
      14,    44,    48,    19,    41,    40,    18,    46,    47,    48,
      23,    25,    26,    27,    45,    19,    40,    24,    13,     8,
      46,    19,    47
};

  /* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_int8 yyr1[] =
{
       0,    28,    29,    30,    31,    31,    31,    32,    32,    32,
      33,    33,    33,    34,    35,    35,    36,    36,    37,    37,
      38,    39,    39,    40,    40,    41,    41,    42,    43,    43,
      43,    43,    44,    45,    45,    45,    45,    46,    46,    47,
      48,    48
};

  /* YYR2[YYN] -- Number of symbols on the right hand side of rule YYN.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     3,     1,     2,     1,     1,     2,     1,     1,
       8,     5,     7,     4,     2,     1,     2,     1,     3,     1,
       1,     3,     3,     2,     1,     1,     1,     3,     4,     4,
       2,     4,     1,     1,     1,     1,     1,     3,     1,     1,
       1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (arch, YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YY_LOCATION_PRINT
#  if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
 }

#   define YY_LOCATION_PRINT(File, Loc)          \
  yy_location_print_ (File, &(Loc))

#  else
#   define YY_LOCATION_PRINT(File, Loc) ((void) 0)
#  endif
# endif /* !defined YY_LOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location, arch); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp, arch_t **arch)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  YY_USE (arch);
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yykind < YYNTOKENS)
    YYPRINT (yyo, yytoknum[yykind], *yyvaluep);
# endif
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp, arch_t **arch)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YY_LOCATION_PRINT (yyo, *yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp, arch);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule, arch_t **arch)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]), arch);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule, arch); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
  YYLTYPE *yylloc;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
      char const *yyp = yystr;
      for (;;)
        switch (*++yyp)
          {
          case '\'':
          case ',':
            goto do_not_strip_quotes;

          case '\\':
            if (*++yyp != '\\')
              goto do_not_strip_quotes;
            else
              goto append;

          append:
          default:
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp, arch_t **arch)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  YY_USE (arch);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (arch_t **arch)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */
  yylsp[0] = yylloc;
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    goto yyexhaustedlab;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          goto yyexhaustedlab;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */

  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      yyerror_range[1] = yylloc;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* architecture: mode rule_set edge_set  */
#line 85 "smudge.y"
                  { (yyval.arch) = create_arch((yyvsp[-2].mode), (yyvsp[-1].list), (yyvsp[0].list)); if(!(yyval.arch)) YYABORT; *arch = (yyval.arch); }
#line 1540 "smudge.tab.c"
    break;

  case 3: /* mode: MODE  */
#line 89 "smudge.y"
                  { (yyval.mode) = get_mode((yyvsp[0].text)); if((yyval.mode) == TAINT_MODE_INVALID) YYERROR; }
#line 1546 "smudge.tab.c"
    break;

  case 4: /* rule_set: rule_set rule  */
#line 93 "smudge.y"
                  { (yyval.list) = (yyvsp[-1].list); if(!append_list((yyval.list), (yyvsp[0].rule))) YYABORT; }
#line 1552 "smudge.tab.c"
    break;

  case 5: /* rule_set: rule  */
#line 95 "smudge.y"
                  { (yyval.list) = get_list((void*)(yyvsp[0].rule)); if(!(yyval.list)) YYABORT; }
#line 1558 "smudge.tab.c"
    break;

  case 6: /* rule_set: NONE  */
#line 97 "smudge.y"
                  { (yyval.list) = NULL; }
#line 1564 "smudge.tab.c"
    break;

  case 7: /* edge_set: edge_set edge_case  */
#line 101 "smudge.y"
                  { (yyval.list) = (yyvsp[-1].list); if(!append_list((yyval.list), (yyvsp[0].edge_case))) YYABORT; }
#line 1570 "smudge.tab.c"
    break;

  case 8: /* edge_set: edge_case  */
#line 103 "smudge.y"
                  { (yyval.list) = get_list((void*)(yyvsp[0].edge_case)); if(!(yyval.list)) YYABORT; }
#line 1576 "smudge.tab.c"
    break;

  case 9: /* edge_set: NONE  */
#line 105 "smudge.y"
                  { (yyval.list) = NULL; }
#line 1582 "smudge.tab.c"
    break;

  case 10: /* rule: mnem_list access_list LPAREN ref_list RPAREN LBRACE taint_list RBRACE  */
#line 109 "smudge.y"
                  { (yyval.rule) = get_rule((yyvsp[-7].list), (yyvsp[-6].list), (yyvsp[-4].list), (yyvsp[-1].list)); if(!(yyval.rule)) YYABORT; }
#line 1588 "smudge.tab.c"
    break;

  case 11: /* rule: mnem_list access_list LBRACE taint_list RBRACE  */
#line 111 "smudge.y"
                  { (yyval.rule) = get_rule((yyvsp[-4].list), (yyvsp[-3].list), NULL, (yyvsp[-1].list)); if(!(yyval.rule)) YYABORT; }
#line 1594 "smudge.tab.c"
    break;

  case 12: /* rule: mnem_list LPAREN ref_list RPAREN LBRACE taint_list RBRACE  */
#line 113 "smudge.y"
                  { (yyval.rule) = get_rule((yyvsp[-6].list), NULL, (yyvsp[-4].list), (yyvsp[-1].list)); if(!(yyval.rule)) YYABORT; }
#line 1600 "smudge.tab.c"
    break;

  case 13: /* edge_case: EDGE_CASE COLON PREDICATE ACTION  */
#line 117 "smudge.y"
                  { (yyval.edge_case) = get_edge_case((yyvsp[-3].text), (yyvsp[-1].text), (yyvsp[0].text)); if(!(yyval.edge_case)) YYABORT; }
#line 1606 "smudge.tab.c"
    break;

  case 14: /* mnem_list: mnem_list NAME  */
#line 121 "smudge.y"
                  { (yyval.list) = (yyvsp[-1].list); if(!append_list((yyval.list), (yyvsp[0].text))) YYABORT; }
#line 1612 "smudge.tab.c"
    break;

  case 15: /* mnem_list: NAME  */
#line 123 "smudge.y"
                  { (yyval.list) = get_list((void*)(yyvsp[0].text)); if(!(yyval.list)) YYABORT; }
#line 1618 "smudge.tab.c"
    break;

  case 16: /* access_list: access_list access  */
#line 127 "smudge.y"
                  { (yyval.list) = (yyvsp[-1].list); if(!append_list((yyval.list), (yyvsp[0].access))) YYABORT; }
#line 1624 "smudge.tab.c"
    break;

  case 17: /* access_list: access  */
#line 129 "smudge.y"
                  { (yyval.list) = get_list((void*)(yyvsp[0].access)); if(!(yyval.list)) YYABORT; }
#line 1630 "smudge.tab.c"
    break;

  case 18: /* ref_list: ref_list COMMA ref  */
#line 133 "smudge.y"
                  { (yyval.list) = (yyvsp[-2].list); if(!append_list((yyval.list), (yyvsp[0].ref))) YYABORT; }
#line 1636 "smudge.tab.c"
    break;

  case 19: /* ref_list: ref  */
#line 135 "smudge.y"
                  { (yyval.list) = get_list((void*)(yyvsp[0].ref)); if(!(yyval.list)) YYABORT; }
#line 1642 "smudge.tab.c"
    break;

  case 20: /* access: ACCESS  */
#line 139 "smudge.y"
                  { (yyval.access) = get_access((yyvsp[0].text)); if(!(yyval.access)) YYABORT; }
#line 1648 "smudge.tab.c"
    break;

  case 21: /* ref: NAME DOT ACCESS  */
#line 142 "smudge.y"
                  { (yyval.ref) = get_ref((yyvsp[-2].text), (yyvsp[0].text)); if(!(yyval.ref)) YYABORT; }
#line 1654 "smudge.tab.c"
    break;

  case 22: /* ref: STACK_REF DOT ACCESS  */
#line 144 "smudge.y"
                  { (yyval.ref) = get_stack_ref((yyvsp[-2].text), (yyvsp[0].text)); if(!(yyval.ref)) YYABORT; }
#line 1660 "smudge.tab.c"
    break;

  case 23: /* taint_list: taint_list taint_step  */
#line 148 "smudge.y"
                  { (yyval.list) = (yyvsp[-1].list); if(!append_list((yyval.list), (yyvsp[0].taint_step))) YYABORT; }
#line 1666 "smudge.tab.c"
    break;

  case 24: /* taint_list: taint_step  */
#line 150 "smudge.y"
                  { (yyval.list) = get_list((void*)(yyvsp[0].taint_step)); if(!(yyval.list)) YYABORT; }
#line 1672 "smudge.tab.c"
    break;

  case 25: /* taint_step: tmp_store  */
#line 154 "smudge.y"
                  { (yyval.taint_step) = get_taint_step_tmp((yyvsp[0].tmp_store)); if(!(yyval.taint_step)) YYABORT; }
#line 1678 "smudge.tab.c"
    break;

  case 26: /* taint_step: taint_store  */
#line 156 "smudge.y"
                  { (yyval.taint_step) = get_taint_step_taint((yyvsp[0].taint_store)); if(!(yyval.taint_step)) YYABORT; }
#line 1684 "smudge.tab.c"
    break;

  case 27: /* tmp_store: TMP EQ taint_src_list  */
#line 160 "smudge.y"
                  { (yyval.tmp_store) = get_tmp_store((yyvsp[-2].text), (yyvsp[0].list)); if(!(yyval.tmp_store)) YYABORT; }
#line 1690 "smudge.tab.c"
    break;

  case 28: /* taint_store: PREDICATE taint_dst assignment taint_src_list  */
#line 164 "smudge.y"
                  { (yyval.taint_store) = get_taint_store((yyvsp[-3].text), (yyvsp[-2].taint), (yyvsp[-1].text), (yyvsp[0].list)); if(!(yyval.taint_store)) YYABORT; }
#line 1696 "smudge.tab.c"
    break;

  case 29: /* taint_store: PREDICATE taint_dst EQ ADDR_OF  */
#line 166 "smudge.y"
                  { (yyval.taint_store) = get_taint_store_addrof((yyvsp[-3].text), (yyvsp[-2].taint), (yyvsp[0].text)); if(!(yyval.taint_store)) YYABORT; }
#line 1702 "smudge.tab.c"
    break;

  case 30: /* taint_store: PREDICATE ACTION  */
#line 168 "smudge.y"
                  { (yyval.taint_store) = get_taint_store_immediate((yyvsp[-1].text), (yyvsp[0].text)); if(!(yyval.taint_store)) YYABORT; }
#line 1708 "smudge.tab.c"
    break;

  case 31: /* taint_store: PREDICATE taint_dst assignment TMP  */
#line 170 "smudge.y"
                  { (yyval.taint_store) = get_taint_store_tmp((yyvsp[-3].text), (yyvsp[-2].taint), (yyvsp[-1].text), (yyvsp[0].text)); if(!(yyval.taint_store)) YYABORT; }
#line 1714 "smudge.tab.c"
    break;

  case 32: /* taint_dst: taint  */
#line 174 "smudge.y"
                  { (yyval.taint) = (yyvsp[0].taint); }
#line 1720 "smudge.tab.c"
    break;

  case 33: /* assignment: EQ  */
#line 178 "smudge.y"
                  { (yyval.text) = (yyvsp[0].text); }
#line 1726 "smudge.tab.c"
    break;

  case 34: /* assignment: CONGR  */
#line 180 "smudge.y"
                  { (yyval.text) = (yyvsp[0].text); }
#line 1732 "smudge.tab.c"
    break;

  case 35: /* assignment: OR_EQ  */
#line 182 "smudge.y"
                  { (yyval.text) = (yyvsp[0].text); }
#line 1738 "smudge.tab.c"
    break;

  case 36: /* assignment: OR_CONGR  */
#line 184 "smudge.y"
                  { (yyval.text) = (yyvsp[0].text); }
#line 1744 "smudge.tab.c"
    break;

  case 37: /* taint_src_list: taint_src_list OR taint_src  */
#line 188 "smudge.y"
                  { (yyval.list) = (yyvsp[-2].list); if(!append_list((yyval.list), (yyvsp[0].taint))) YYABORT; }
#line 1750 "smudge.tab.c"
    break;

  case 38: /* taint_src_list: taint_src  */
#line 190 "smudge.y"
                  { (yyval.list) = get_list((void*)(yyvsp[0].taint)); if(!(yyval.list)) YYABORT; }
#line 1756 "smudge.tab.c"
    break;

  case 39: /* taint_src: taint  */
#line 194 "smudge.y"
                  { (yyval.taint) = (yyvsp[0].taint); }
#line 1762 "smudge.tab.c"
    break;

  case 40: /* taint: TAINT  */
#line 198 "smudge.y"
                  { (yyval.taint) = get_taint((yyvsp[0].text), TAINT_KIND_MODE_DEFINED); if(!(yyval.taint)) YYABORT; }
#line 1768 "smudge.tab.c"
    break;

  case 41: /* taint: BIT_TAINT  */
#line 200 "smudge.y"
                  { (yyval.taint) = get_taint((yyvsp[0].text), TAINT_KIND_BIT); if(!(yyval.taint)) YYABORT; }
#line 1774 "smudge.tab.c"
    break;


#line 1778 "smudge.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken, &yylloc};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (arch, yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          goto yyexhaustedlab;
      }
    }

  yyerror_range[1] = yylloc;
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, &yylloc, arch);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp, arch);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;


#if 1
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (arch, YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturn;
#endif


/*-------------------------------------------------------.
| yyreturn -- parsing is finished, clean up and return.  |
`-------------------------------------------------------*/
yyreturn:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc, arch);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp, arch);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 203 "smudge.y"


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

