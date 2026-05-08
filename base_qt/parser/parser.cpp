/* A Bison parser, made by GNU Bison 3.8.2.  */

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
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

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
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1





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

#include "parser.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_INT = 3,                        /* INT  */
  YYSYMBOL_FLOAT = 4,                      /* FLOAT  */
  YYSYMBOL_IDENT = 5,                      /* IDENT  */
  YYSYMBOL_STRING_LITERAL = 6,             /* STRING_LITERAL  */
  YYSYMBOL_LET = 7,                        /* LET  */
  YYSYMBOL_FOR = 8,                        /* FOR  */
  YYSYMBOL_IN = 9,                         /* IN  */
  YYSYMBOL_IF = 10,                        /* IF  */
  YYSYMBOL_ELSE = 11,                      /* ELSE  */
  YYSYMBOL_FN = 12,                        /* FN  */
  YYSYMBOL_RULE = 13,                      /* RULE  */
  YYSYMBOL_SPLIT = 14,                     /* SPLIT  */
  YYSYMBOL_LBRACE = 15,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 16,                    /* RBRACE  */
  YYSYMBOL_LBRACKET = 17,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 18,                  /* RBRACKET  */
  YYSYMBOL_LPAREN = 19,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 20,                    /* RPAREN  */
  YYSYMBOL_COMMA = 21,                     /* COMMA  */
  YYSYMBOL_DOT = 22,                       /* DOT  */
  YYSYMBOL_ASSIGN = 23,                    /* ASSIGN  */
  YYSYMBOL_RANGE = 24,                     /* RANGE  */
  YYSYMBOL_PLUS = 25,                      /* PLUS  */
  YYSYMBOL_MINUS = 26,                     /* MINUS  */
  YYSYMBOL_STAR = 27,                      /* STAR  */
  YYSYMBOL_SLASH = 28,                     /* SLASH  */
  YYSYMBOL_PERCENT = 29,                   /* PERCENT  */
  YYSYMBOL_LT = 30,                        /* LT  */
  YYSYMBOL_GT = 31,                        /* GT  */
  YYSYMBOL_LE = 32,                        /* LE  */
  YYSYMBOL_GE = 33,                        /* GE  */
  YYSYMBOL_EQ = 34,                        /* EQ  */
  YYSYMBOL_NE = 35,                        /* NE  */
  YYSYMBOL_AND = 36,                       /* AND  */
  YYSYMBOL_OR = 37,                        /* OR  */
  YYSYMBOL_NOT = 38,                       /* NOT  */
  YYSYMBOL_YYACCEPT = 39,                  /* $accept  */
  YYSYMBOL_program = 40,                   /* program  */
  YYSYMBOL_stmt_list = 41,                 /* stmt_list  */
  YYSYMBOL_stmt = 42,                      /* stmt  */
  YYSYMBOL_let_stmt = 43,                  /* let_stmt  */
  YYSYMBOL_assign_stmt = 44,               /* assign_stmt  */
  YYSYMBOL_tuple_assign_stmt = 45,         /* tuple_assign_stmt  */
  YYSYMBOL_tuple_lhs = 46,                 /* tuple_lhs  */
  YYSYMBOL_call_stmt = 47,                 /* call_stmt  */
  YYSYMBOL_call_expr = 48,                 /* call_expr  */
  YYSYMBOL_arg_list_opt = 49,              /* arg_list_opt  */
  YYSYMBOL_arg_list = 50,                  /* arg_list  */
  YYSYMBOL_for_stmt = 51,                  /* for_stmt  */
  YYSYMBOL_if_stmt = 52,                   /* if_stmt  */
  YYSYMBOL_fn_stmt = 53,                   /* fn_stmt  */
  YYSYMBOL_rule_stmt = 54,                 /* rule_stmt  */
  YYSYMBOL_split_stmt = 55,                /* split_stmt  */
  YYSYMBOL_param_list_opt = 56,            /* param_list_opt  */
  YYSYMBOL_param_list = 57,                /* param_list  */
  YYSYMBOL_else_part = 58,                 /* else_part  */
  YYSYMBOL_block = 59,                     /* block  */
  YYSYMBOL_expr = 60,                      /* expr  */
  YYSYMBOL_or_expr = 61,                   /* or_expr  */
  YYSYMBOL_and_expr = 62,                  /* and_expr  */
  YYSYMBOL_cmp_expr = 63,                  /* cmp_expr  */
  YYSYMBOL_range_expr = 64,                /* range_expr  */
  YYSYMBOL_add_expr = 65,                  /* add_expr  */
  YYSYMBOL_mul_expr = 66,                  /* mul_expr  */
  YYSYMBOL_unary = 67,                     /* unary  */
  YYSYMBOL_primary = 68                    /* primary  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;



/* Unqualified %code blocks.  */
#line 34 "parser\\parser.y"

	#include <cstdio>
	#include <cstdlib>
	#include <iostream>

	using namespace edifice;

	extern int yylex();
	extern int yylineno;
	extern void yyerror(const char* s);

	// Parser output: populated by the top-level production. MainWindow reads
	// this after yyparse() returns, then runs Interpreter on it.
	std::unique_ptr<BlockStmt> g_program;

	// Helper templates: take a raw pointer (newly heap-allocated by the
	// action), set its line number from yylineno, and wrap in a unique_ptr
	// for transfer to a parent node via the YYSTYPE pointer fields.
	template<typename T> static T* newNode() { T* p = new T(); p->line = yylineno; return p; }

#line 193 "parser\\parser.cpp"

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
typedef yytype_uint8 yy_state_t;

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

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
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

#if !defined yyoverflow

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
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   135

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  39
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  30
/* YYNRULES -- Number of rules.  */
#define YYNRULES  73
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  144

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   293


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
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    97,    97,   107,   108,   112,   113,   114,   115,   116,
     117,   118,   119,   120,   121,   125,   134,   143,   153,   154,
     158,   166,   173,   184,   185,   189,   190,   194,   204,   214,
     225,   231,   244,   252,   267,   268,   272,   273,   277,   278,
     279,   283,   293,   297,   298,   305,   306,   313,   314,   315,
     316,   317,   318,   319,   323,   324,   331,   332,   333,   337,
     338,   339,   340,   344,   345,   346,   350,   351,   352,   353,
     354,   360,   366,   367
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "INT", "FLOAT",
  "IDENT", "STRING_LITERAL", "LET", "FOR", "IN", "IF", "ELSE", "FN",
  "RULE", "SPLIT", "LBRACE", "RBRACE", "LBRACKET", "RBRACKET", "LPAREN",
  "RPAREN", "COMMA", "DOT", "ASSIGN", "RANGE", "PLUS", "MINUS", "STAR",
  "SLASH", "PERCENT", "LT", "GT", "LE", "GE", "EQ", "NE", "AND", "OR",
  "NOT", "$accept", "program", "stmt_list", "stmt", "let_stmt",
  "assign_stmt", "tuple_assign_stmt", "tuple_lhs", "call_stmt",
  "call_expr", "arg_list_opt", "arg_list", "for_stmt", "if_stmt",
  "fn_stmt", "rule_stmt", "split_stmt", "param_list_opt", "param_list",
  "else_part", "block", "expr", "or_expr", "and_expr", "cmp_expr",
  "range_expr", "add_expr", "mul_expr", "unary", "primary", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-38)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
     -38,     7,    56,   -38,    29,    15,    21,     5,    35,    45,
      37,   -38,     5,   -38,   -38,   -38,   -38,   -38,   -38,   -38,
     -38,   -38,   -38,   -38,   -38,     5,    60,     5,    39,    58,
     -38,   -38,    19,   -38,     5,     5,     5,     5,   -38,    67,
      50,    53,   -17,   -38,    52,    57,   -38,    82,    81,     4,
       5,    20,    59,   -38,    83,    80,   -38,    85,   -38,     5,
       5,    84,    86,   -38,   -38,    94,     5,     5,     5,     5,
       5,     5,     5,     5,     5,     5,     5,     5,     5,     5,
       5,   102,   102,   -38,    87,   -38,    88,     5,   -38,     5,
       5,   -38,    67,   -38,   -38,    27,   -38,    53,   -17,   -38,
     -38,   -38,   -38,   -38,   -38,    47,    57,    57,   -38,   -38,
     -38,    91,   -38,    92,    93,    96,     5,   108,   -38,   -38,
      97,   -38,   -38,   -38,   -38,    67,   113,    67,    99,    19,
     -38,   -38,   -38,   -38,   -38,   105,   116,    95,    41,   -38,
     118,   104,   109,   -38
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     2,     1,     0,     0,     0,     0,     0,     0,
       0,     3,     0,     4,     5,     7,     6,    13,    20,     8,
       9,    10,    11,    12,    14,    23,     0,     0,     0,     0,
      66,    67,    69,    68,    23,     0,     0,     0,    72,     0,
      42,    43,    45,    47,    54,    56,    59,    63,     0,     0,
       0,     0,     0,    18,     0,    24,    25,     0,    16,     0,
       0,     0,     0,    64,    65,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    34,    34,    30,     0,    41,     0,     0,    21,     0,
      23,    15,     0,    70,    73,     0,    28,    44,    46,    48,
      49,    50,    51,    52,    53,    55,    57,    58,    60,    61,
      62,     0,    36,     0,    35,     0,     0,     0,    19,    26,
       0,    27,    40,    39,    71,     0,     0,     0,     0,     0,
      17,    22,    29,    37,    31,     0,     0,     0,     0,    32,
       0,     0,     0,    33
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -38,   -38,   115,   -38,   -38,   -38,   -38,   -38,   -38,    -2,
     -31,   -38,   -38,    32,   -38,   -38,   -38,    46,   -38,   -38,
     -37,    -6,   -38,    63,    64,    23,    61,    22,   -32,   -38
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     1,     2,    13,    14,    15,    16,    52,    17,    38,
      54,    55,    19,    20,    21,    22,    23,   113,   114,    96,
      24,    56,    40,    41,    42,    43,    44,    45,    46,    47
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      18,    39,    65,    61,    63,    64,    53,     3,    30,    31,
      32,    33,    83,    68,    69,    70,    71,    72,    73,    11,
      28,    58,    34,    82,    35,     4,    29,     5,     6,    62,
       7,    36,     8,     9,    10,    11,    85,     7,    25,    12,
      48,    26,    11,    37,    84,   108,   109,   110,    25,    18,
      49,    26,    27,    91,    92,   121,    50,   139,   123,   120,
     140,     4,    59,     5,     6,    57,     7,    60,     8,     9,
      10,    11,    75,    76,   111,    12,    74,    75,    76,    86,
      87,   118,    11,   119,    77,    78,    79,    66,   132,    67,
     134,    99,   100,   101,   102,   103,   104,   106,   107,    80,
      81,    89,    93,    88,    90,    95,    94,   112,   116,   124,
     128,   117,   125,   129,   126,   130,   127,   131,   133,   135,
     136,   137,   138,   141,   142,   143,    51,   122,   115,    97,
       0,    98,     0,     0,     0,   105
};

static const yytype_int8 yycheck[] =
{
       2,     7,    39,    34,    36,    37,    12,     0,     3,     4,
       5,     6,    49,    30,    31,    32,    33,    34,    35,    15,
       5,    27,    17,    19,    19,     5,     5,     7,     8,    35,
      10,    26,    12,    13,    14,    15,    16,    10,    19,    19,
       5,    22,    15,    38,    50,    77,    78,    79,    19,    51,
       5,    22,    23,    59,    60,    92,    19,    16,    95,    90,
      19,     5,    23,     7,     8,     5,    10,     9,    12,    13,
      14,    15,    25,    26,    80,    19,    24,    25,    26,    20,
      21,    87,    15,    89,    27,    28,    29,    37,   125,    36,
     127,    68,    69,    70,    71,    72,    73,    75,    76,    17,
      19,    21,    18,    20,    19,    11,    20,     5,    21,    18,
     116,    23,    20,     5,    21,   117,    20,    20,     5,    20,
      15,     5,    27,     5,    20,    16,    11,    95,    82,    66,
      -1,    67,    -1,    -1,    -1,    74
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    40,    41,     0,     5,     7,     8,    10,    12,    13,
      14,    15,    19,    42,    43,    44,    45,    47,    48,    51,
      52,    53,    54,    55,    59,    19,    22,    23,     5,     5,
       3,     4,     5,     6,    17,    19,    26,    38,    48,    60,
      61,    62,    63,    64,    65,    66,    67,    68,     5,     5,
      19,    41,    46,    60,    49,    50,    60,     5,    60,    23,
       9,    49,    60,    67,    67,    59,    37,    36,    30,    31,
      32,    33,    34,    35,    24,    25,    26,    27,    28,    29,
      17,    19,    19,    59,    60,    16,    20,    21,    20,    21,
      19,    60,    60,    18,    20,    11,    58,    62,    63,    64,
      64,    64,    64,    64,    64,    65,    66,    66,    67,    67,
      67,    60,     5,    56,    57,    56,    21,    23,    60,    60,
      49,    59,    52,    59,    18,    20,    21,    20,    60,     5,
      48,    20,    59,     5,    59,    20,    15,     5,    27,    16,
      19,     5,    20,    16
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    39,    40,    41,    41,    42,    42,    42,    42,    42,
      42,    42,    42,    42,    42,    43,    44,    45,    46,    46,
      47,    48,    48,    49,    49,    50,    50,    51,    52,    53,
      54,    54,    55,    55,    56,    56,    57,    57,    58,    58,
      58,    59,    60,    61,    61,    62,    62,    63,    63,    63,
      63,    63,    63,    63,    64,    64,    65,    65,    65,    66,
      66,    66,    66,    67,    67,    67,    68,    68,    68,    68,
      68,    68,    68,    68
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     0,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     4,     3,     5,     1,     3,
       1,     4,     6,     0,     1,     1,     3,     5,     4,     6,
       3,     6,    10,    13,     0,     1,     1,     3,     0,     2,
       2,     3,     1,     1,     3,     1,     3,     1,     3,     3,
       3,     3,     3,     3,     1,     3,     1,     3,     3,     1,
       3,     3,     3,     1,     2,     2,     1,     1,     1,     1,
       3,     4,     1,     3
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = TOK_YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == TOK_YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use TOK_YYerror or TOK_YYUNDEF. */
#define YYERRCODE TOK_YYUNDEF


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




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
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
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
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






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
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
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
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

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = TOK_YYEMPTY; /* Cause a token to be read.  */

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
    YYNOMEM;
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

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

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
  if (yychar == TOK_YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= TOK_YYEOF)
    {
      yychar = TOK_YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == TOK_YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = TOK_YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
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

  /* Discard the shifted token.  */
  yychar = TOK_YYEMPTY;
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


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: stmt_list  */
#line 97 "parser\\parser.y"
                     {
		auto* b = newNode<BlockStmt>();
		b->stmts = std::move(*(yyvsp[0].stmtList));
		delete (yyvsp[0].stmtList);
		g_program.reset(b);
		(yyval.block) = b;
	}
#line 1245 "parser\\parser.cpp"
    break;

  case 3: /* stmt_list: %empty  */
#line 107 "parser\\parser.y"
                              { (yyval.stmtList) = new std::vector<StmtPtr>(); }
#line 1251 "parser\\parser.cpp"
    break;

  case 4: /* stmt_list: stmt_list stmt  */
#line 108 "parser\\parser.y"
                              { (yyvsp[-1].stmtList)->emplace_back((yyvsp[0].stmt)); (yyval.stmtList) = (yyvsp[-1].stmtList); }
#line 1257 "parser\\parser.cpp"
    break;

  case 5: /* stmt: let_stmt  */
#line 112 "parser\\parser.y"
                              { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1263 "parser\\parser.cpp"
    break;

  case 6: /* stmt: tuple_assign_stmt  */
#line 113 "parser\\parser.y"
                              { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1269 "parser\\parser.cpp"
    break;

  case 7: /* stmt: assign_stmt  */
#line 114 "parser\\parser.y"
                              { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1275 "parser\\parser.cpp"
    break;

  case 8: /* stmt: for_stmt  */
#line 115 "parser\\parser.y"
                              { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1281 "parser\\parser.cpp"
    break;

  case 9: /* stmt: if_stmt  */
#line 116 "parser\\parser.y"
                              { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1287 "parser\\parser.cpp"
    break;

  case 10: /* stmt: fn_stmt  */
#line 117 "parser\\parser.y"
                              { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1293 "parser\\parser.cpp"
    break;

  case 11: /* stmt: rule_stmt  */
#line 118 "parser\\parser.y"
                              { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1299 "parser\\parser.cpp"
    break;

  case 12: /* stmt: split_stmt  */
#line 119 "parser\\parser.y"
                              { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1305 "parser\\parser.cpp"
    break;

  case 13: /* stmt: call_stmt  */
#line 120 "parser\\parser.y"
                              { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1311 "parser\\parser.cpp"
    break;

  case 14: /* stmt: block  */
#line 121 "parser\\parser.y"
                              { (yyval.stmt) = (yyvsp[0].block); }
#line 1317 "parser\\parser.cpp"
    break;

  case 15: /* let_stmt: LET IDENT ASSIGN expr  */
#line 125 "parser\\parser.y"
                                {
		auto* n = newNode<LetStmt>();
		n->name = (yyvsp[-2].sval); free((yyvsp[-2].sval));
		n->value.reset((yyvsp[0].expr));
		(yyval.stmt) = n;
	}
#line 1328 "parser\\parser.cpp"
    break;

  case 16: /* assign_stmt: IDENT ASSIGN expr  */
#line 134 "parser\\parser.y"
                            {
		auto* n = newNode<AssignStmt>();
		n->name = (yyvsp[-2].sval); free((yyvsp[-2].sval));
		n->value.reset((yyvsp[0].expr));
		(yyval.stmt) = n;
	}
#line 1339 "parser\\parser.cpp"
    break;

  case 17: /* tuple_assign_stmt: LPAREN tuple_lhs RPAREN ASSIGN call_expr  */
#line 143 "parser\\parser.y"
                                                   {
		auto* n = newNode<TupleAssignStmt>();
		n->names = std::move(*(yyvsp[-3].exprList));
		delete (yyvsp[-3].exprList);
		n->call.reset((yyvsp[0].call));
		(yyval.stmt) = n;
	}
#line 1351 "parser\\parser.cpp"
    break;

  case 18: /* tuple_lhs: expr  */
#line 153 "parser\\parser.y"
                                { auto* v = new std::vector<ExprPtr>(); v->emplace_back((yyvsp[0].expr)); (yyval.exprList) = v; }
#line 1357 "parser\\parser.cpp"
    break;

  case 19: /* tuple_lhs: tuple_lhs COMMA expr  */
#line 154 "parser\\parser.y"
                                { (yyvsp[-2].exprList)->emplace_back((yyvsp[0].expr)); (yyval.exprList) = (yyvsp[-2].exprList); }
#line 1363 "parser\\parser.cpp"
    break;

  case 20: /* call_stmt: call_expr  */
#line 158 "parser\\parser.y"
                    {
		auto* n = newNode<CallStmt>();
		n->call.reset((yyvsp[0].call));
		(yyval.stmt) = n;
	}
#line 1373 "parser\\parser.cpp"
    break;

  case 21: /* call_expr: IDENT LPAREN arg_list_opt RPAREN  */
#line 166 "parser\\parser.y"
                                           {
		auto* c = newNode<CallExpr>();
		c->callee = (yyvsp[-3].sval); free((yyvsp[-3].sval));
		c->args = std::move(*(yyvsp[-1].exprList));
		delete (yyvsp[-1].exprList);
		(yyval.call) = c;
	}
#line 1385 "parser\\parser.cpp"
    break;

  case 22: /* call_expr: IDENT DOT IDENT LPAREN arg_list_opt RPAREN  */
#line 173 "parser\\parser.y"
                                                     {
		auto* c = newNode<CallExpr>();
		c->receiver = (yyvsp[-5].sval); free((yyvsp[-5].sval));
		c->callee   = (yyvsp[-3].sval); free((yyvsp[-3].sval));
		c->args = std::move(*(yyvsp[-1].exprList));
		delete (yyvsp[-1].exprList);
		(yyval.call) = c;
	}
#line 1398 "parser\\parser.cpp"
    break;

  case 23: /* arg_list_opt: %empty  */
#line 184 "parser\\parser.y"
                              { (yyval.exprList) = new std::vector<ExprPtr>(); }
#line 1404 "parser\\parser.cpp"
    break;

  case 24: /* arg_list_opt: arg_list  */
#line 185 "parser\\parser.y"
                              { (yyval.exprList) = (yyvsp[0].exprList); }
#line 1410 "parser\\parser.cpp"
    break;

  case 25: /* arg_list: expr  */
#line 189 "parser\\parser.y"
                              { auto* v = new std::vector<ExprPtr>(); v->emplace_back((yyvsp[0].expr)); (yyval.exprList) = v; }
#line 1416 "parser\\parser.cpp"
    break;

  case 26: /* arg_list: arg_list COMMA expr  */
#line 190 "parser\\parser.y"
                              { (yyvsp[-2].exprList)->emplace_back((yyvsp[0].expr)); (yyval.exprList) = (yyvsp[-2].exprList); }
#line 1422 "parser\\parser.cpp"
    break;

  case 27: /* for_stmt: FOR IDENT IN expr block  */
#line 194 "parser\\parser.y"
                                  {
		auto* n = newNode<ForStmt>();
		n->var = (yyvsp[-3].sval); free((yyvsp[-3].sval));
		n->iterable.reset((yyvsp[-1].expr));
		n->body.reset((yyvsp[0].block));
		(yyval.stmt) = n;
	}
#line 1434 "parser\\parser.cpp"
    break;

  case 28: /* if_stmt: IF expr block else_part  */
#line 204 "parser\\parser.y"
                                  {
		auto* n = newNode<IfStmt>();
		n->cond.reset((yyvsp[-2].expr));
		n->thenBlk.reset((yyvsp[-1].block));
		n->elseStmt.reset((yyvsp[0].stmt));
		(yyval.stmt) = n;
	}
#line 1446 "parser\\parser.cpp"
    break;

  case 29: /* fn_stmt: FN IDENT LPAREN param_list_opt RPAREN block  */
#line 214 "parser\\parser.y"
                                                      {
		auto* n = newNode<FnDefStmt>();
		n->name = (yyvsp[-4].sval); free((yyvsp[-4].sval));
		n->params = std::move(*(yyvsp[-2].strList));
		delete (yyvsp[-2].strList);
		n->body.reset((yyvsp[0].block));
		(yyval.stmt) = n;
	}
#line 1459 "parser\\parser.cpp"
    break;

  case 30: /* rule_stmt: RULE IDENT block  */
#line 225 "parser\\parser.y"
                           {
		auto* n = newNode<RuleDefStmt>();
		n->name = (yyvsp[-1].sval); free((yyvsp[-1].sval));
		n->body.reset((yyvsp[0].block));
		(yyval.stmt) = n;
	}
#line 1470 "parser\\parser.cpp"
    break;

  case 31: /* rule_stmt: RULE IDENT LPAREN param_list_opt RPAREN block  */
#line 231 "parser\\parser.y"
                                                        {
		auto* n = newNode<RuleDefStmt>();
		n->name = (yyvsp[-4].sval); free((yyvsp[-4].sval));
		n->params = std::move(*(yyvsp[-2].strList)); delete (yyvsp[-2].strList);
		n->body.reset((yyvsp[0].block));
		(yyval.stmt) = n;
	}
#line 1482 "parser\\parser.cpp"
    break;

  case 32: /* split_stmt: SPLIT LPAREN expr COMMA expr RPAREN LBRACE IDENT STAR RBRACE  */
#line 244 "parser\\parser.y"
                                                                       {
		auto* n = newNode<SplitStmt>();
		n->axis.reset((yyvsp[-7].expr));
		n->pcts.reset((yyvsp[-5].expr));
		n->childRule = (yyvsp[-2].sval); free((yyvsp[-2].sval));
		n->passIndex = false;
		(yyval.stmt) = n;
	}
#line 1495 "parser\\parser.cpp"
    break;

  case 33: /* split_stmt: SPLIT LPAREN expr COMMA expr RPAREN LBRACE IDENT STAR LPAREN IDENT RPAREN RBRACE  */
#line 252 "parser\\parser.y"
                                                                                           {
		auto* n = newNode<SplitStmt>();
		n->axis.reset((yyvsp[-10].expr));
		n->pcts.reset((yyvsp[-8].expr));
		n->childRule = (yyvsp[-5].sval); free((yyvsp[-5].sval));
		n->passIndex = true;
		/* Inner IDENT is purely a placeholder (e.g. "idx"). The interpreter
		   binds the iteration index to the rule's first declared param
		   regardless of what name is written here. */
		free((yyvsp[-2].sval));
		(yyval.stmt) = n;
	}
#line 1512 "parser\\parser.cpp"
    break;

  case 34: /* param_list_opt: %empty  */
#line 267 "parser\\parser.y"
                              { (yyval.strList) = new std::vector<std::string>(); }
#line 1518 "parser\\parser.cpp"
    break;

  case 35: /* param_list_opt: param_list  */
#line 268 "parser\\parser.y"
                              { (yyval.strList) = (yyvsp[0].strList); }
#line 1524 "parser\\parser.cpp"
    break;

  case 36: /* param_list: IDENT  */
#line 272 "parser\\parser.y"
                                 { auto* v = new std::vector<std::string>(); v->emplace_back((yyvsp[0].sval)); free((yyvsp[0].sval)); (yyval.strList) = v; }
#line 1530 "parser\\parser.cpp"
    break;

  case 37: /* param_list: param_list COMMA IDENT  */
#line 273 "parser\\parser.y"
                                 { (yyvsp[-2].strList)->emplace_back((yyvsp[0].sval)); free((yyvsp[0].sval)); (yyval.strList) = (yyvsp[-2].strList); }
#line 1536 "parser\\parser.cpp"
    break;

  case 38: /* else_part: %empty  */
#line 277 "parser\\parser.y"
                              { (yyval.stmt) = nullptr; }
#line 1542 "parser\\parser.cpp"
    break;

  case 39: /* else_part: ELSE block  */
#line 278 "parser\\parser.y"
                              { (yyval.stmt) = static_cast<Stmt*>((yyvsp[0].block)); }
#line 1548 "parser\\parser.cpp"
    break;

  case 40: /* else_part: ELSE if_stmt  */
#line 279 "parser\\parser.y"
                              { (yyval.stmt) = (yyvsp[0].stmt); }
#line 1554 "parser\\parser.cpp"
    break;

  case 41: /* block: LBRACE stmt_list RBRACE  */
#line 283 "parser\\parser.y"
                                  {
		auto* b = newNode<BlockStmt>();
		b->stmts = std::move(*(yyvsp[-1].stmtList));
		delete (yyvsp[-1].stmtList);
		(yyval.block) = b;
	}
#line 1565 "parser\\parser.cpp"
    break;

  case 42: /* expr: or_expr  */
#line 293 "parser\\parser.y"
                              { (yyval.expr) = (yyvsp[0].expr); }
#line 1571 "parser\\parser.cpp"
    break;

  case 43: /* or_expr: and_expr  */
#line 297 "parser\\parser.y"
                                     { (yyval.expr) = (yyvsp[0].expr); }
#line 1577 "parser\\parser.cpp"
    break;

  case 44: /* or_expr: or_expr OR and_expr  */
#line 298 "parser\\parser.y"
                                     {
		auto* b = newNode<BinaryExpr>(); b->op = "||";
		b->lhs.reset((yyvsp[-2].expr)); b->rhs.reset((yyvsp[0].expr)); (yyval.expr) = b;
	}
#line 1586 "parser\\parser.cpp"
    break;

  case 45: /* and_expr: cmp_expr  */
#line 305 "parser\\parser.y"
                                     { (yyval.expr) = (yyvsp[0].expr); }
#line 1592 "parser\\parser.cpp"
    break;

  case 46: /* and_expr: and_expr AND cmp_expr  */
#line 306 "parser\\parser.y"
                                     {
		auto* b = newNode<BinaryExpr>(); b->op = "&&";
		b->lhs.reset((yyvsp[-2].expr)); b->rhs.reset((yyvsp[0].expr)); (yyval.expr) = b;
	}
#line 1601 "parser\\parser.cpp"
    break;

  case 47: /* cmp_expr: range_expr  */
#line 313 "parser\\parser.y"
                                     { (yyval.expr) = (yyvsp[0].expr); }
#line 1607 "parser\\parser.cpp"
    break;

  case 48: /* cmp_expr: cmp_expr LT range_expr  */
#line 314 "parser\\parser.y"
                                     { auto* b = newNode<BinaryExpr>(); b->op = "<";  b->lhs.reset((yyvsp[-2].expr)); b->rhs.reset((yyvsp[0].expr)); (yyval.expr) = b; }
#line 1613 "parser\\parser.cpp"
    break;

  case 49: /* cmp_expr: cmp_expr GT range_expr  */
#line 315 "parser\\parser.y"
                                     { auto* b = newNode<BinaryExpr>(); b->op = ">";  b->lhs.reset((yyvsp[-2].expr)); b->rhs.reset((yyvsp[0].expr)); (yyval.expr) = b; }
#line 1619 "parser\\parser.cpp"
    break;

  case 50: /* cmp_expr: cmp_expr LE range_expr  */
#line 316 "parser\\parser.y"
                                     { auto* b = newNode<BinaryExpr>(); b->op = "<="; b->lhs.reset((yyvsp[-2].expr)); b->rhs.reset((yyvsp[0].expr)); (yyval.expr) = b; }
#line 1625 "parser\\parser.cpp"
    break;

  case 51: /* cmp_expr: cmp_expr GE range_expr  */
#line 317 "parser\\parser.y"
                                     { auto* b = newNode<BinaryExpr>(); b->op = ">="; b->lhs.reset((yyvsp[-2].expr)); b->rhs.reset((yyvsp[0].expr)); (yyval.expr) = b; }
#line 1631 "parser\\parser.cpp"
    break;

  case 52: /* cmp_expr: cmp_expr EQ range_expr  */
#line 318 "parser\\parser.y"
                                     { auto* b = newNode<BinaryExpr>(); b->op = "=="; b->lhs.reset((yyvsp[-2].expr)); b->rhs.reset((yyvsp[0].expr)); (yyval.expr) = b; }
#line 1637 "parser\\parser.cpp"
    break;

  case 53: /* cmp_expr: cmp_expr NE range_expr  */
#line 319 "parser\\parser.y"
                                     { auto* b = newNode<BinaryExpr>(); b->op = "!="; b->lhs.reset((yyvsp[-2].expr)); b->rhs.reset((yyvsp[0].expr)); (yyval.expr) = b; }
#line 1643 "parser\\parser.cpp"
    break;

  case 54: /* range_expr: add_expr  */
#line 323 "parser\\parser.y"
                                     { (yyval.expr) = (yyvsp[0].expr); }
#line 1649 "parser\\parser.cpp"
    break;

  case 55: /* range_expr: add_expr RANGE add_expr  */
#line 324 "parser\\parser.y"
                                     {
		auto* r = newNode<RangeExpr>();
		r->lo.reset((yyvsp[-2].expr)); r->hi.reset((yyvsp[0].expr)); (yyval.expr) = r;
	}
#line 1658 "parser\\parser.cpp"
    break;

  case 56: /* add_expr: mul_expr  */
#line 331 "parser\\parser.y"
                                     { (yyval.expr) = (yyvsp[0].expr); }
#line 1664 "parser\\parser.cpp"
    break;

  case 57: /* add_expr: add_expr PLUS mul_expr  */
#line 332 "parser\\parser.y"
                                     { auto* b = newNode<BinaryExpr>(); b->op = "+"; b->lhs.reset((yyvsp[-2].expr)); b->rhs.reset((yyvsp[0].expr)); (yyval.expr) = b; }
#line 1670 "parser\\parser.cpp"
    break;

  case 58: /* add_expr: add_expr MINUS mul_expr  */
#line 333 "parser\\parser.y"
                                     { auto* b = newNode<BinaryExpr>(); b->op = "-"; b->lhs.reset((yyvsp[-2].expr)); b->rhs.reset((yyvsp[0].expr)); (yyval.expr) = b; }
#line 1676 "parser\\parser.cpp"
    break;

  case 59: /* mul_expr: unary  */
#line 337 "parser\\parser.y"
                                     { (yyval.expr) = (yyvsp[0].expr); }
#line 1682 "parser\\parser.cpp"
    break;

  case 60: /* mul_expr: mul_expr STAR unary  */
#line 338 "parser\\parser.y"
                                     { auto* b = newNode<BinaryExpr>(); b->op = "*"; b->lhs.reset((yyvsp[-2].expr)); b->rhs.reset((yyvsp[0].expr)); (yyval.expr) = b; }
#line 1688 "parser\\parser.cpp"
    break;

  case 61: /* mul_expr: mul_expr SLASH unary  */
#line 339 "parser\\parser.y"
                                     { auto* b = newNode<BinaryExpr>(); b->op = "/"; b->lhs.reset((yyvsp[-2].expr)); b->rhs.reset((yyvsp[0].expr)); (yyval.expr) = b; }
#line 1694 "parser\\parser.cpp"
    break;

  case 62: /* mul_expr: mul_expr PERCENT unary  */
#line 340 "parser\\parser.y"
                                     { auto* b = newNode<BinaryExpr>(); b->op = "%"; b->lhs.reset((yyvsp[-2].expr)); b->rhs.reset((yyvsp[0].expr)); (yyval.expr) = b; }
#line 1700 "parser\\parser.cpp"
    break;

  case 63: /* unary: primary  */
#line 344 "parser\\parser.y"
                                     { (yyval.expr) = (yyvsp[0].expr); }
#line 1706 "parser\\parser.cpp"
    break;

  case 64: /* unary: MINUS unary  */
#line 345 "parser\\parser.y"
                                     { auto* u = newNode<UnaryExpr>(); u->op = "-"; u->rhs.reset((yyvsp[0].expr)); (yyval.expr) = u; }
#line 1712 "parser\\parser.cpp"
    break;

  case 65: /* unary: NOT unary  */
#line 346 "parser\\parser.y"
                                     { auto* u = newNode<UnaryExpr>(); u->op = "!"; u->rhs.reset((yyvsp[0].expr)); (yyval.expr) = u; }
#line 1718 "parser\\parser.cpp"
    break;

  case 66: /* primary: INT  */
#line 350 "parser\\parser.y"
                                     { auto* n = newNode<NumLit>(); n->value = Value::makeInt((yyvsp[0].ival));   (yyval.expr) = n; }
#line 1724 "parser\\parser.cpp"
    break;

  case 67: /* primary: FLOAT  */
#line 351 "parser\\parser.y"
                                     { auto* n = newNode<NumLit>(); n->value = Value::makeDouble((yyvsp[0].dval)); (yyval.expr) = n; }
#line 1730 "parser\\parser.cpp"
    break;

  case 68: /* primary: STRING_LITERAL  */
#line 352 "parser\\parser.y"
                                     { auto* n = newNode<StrLit>(); n->value = (yyvsp[0].sval); free((yyvsp[0].sval)); (yyval.expr) = n; }
#line 1736 "parser\\parser.cpp"
    break;

  case 69: /* primary: IDENT  */
#line 353 "parser\\parser.y"
                                     { auto* n = newNode<IdentRef>(); n->name = (yyvsp[0].sval); free((yyvsp[0].sval)); (yyval.expr) = n; }
#line 1742 "parser\\parser.cpp"
    break;

  case 70: /* primary: LBRACKET arg_list_opt RBRACKET  */
#line 354 "parser\\parser.y"
                                         {
		auto* a = newNode<ArrayLit>();
		a->elems = std::move(*(yyvsp[-1].exprList));
		delete (yyvsp[-1].exprList);
		(yyval.expr) = a;
	}
#line 1753 "parser\\parser.cpp"
    break;

  case 71: /* primary: primary LBRACKET expr RBRACKET  */
#line 360 "parser\\parser.y"
                                         {
		auto* x = newNode<IndexExpr>();
		x->container.reset((yyvsp[-3].expr));
		x->index.reset((yyvsp[-1].expr));
		(yyval.expr) = x;
	}
#line 1764 "parser\\parser.cpp"
    break;

  case 72: /* primary: call_expr  */
#line 366 "parser\\parser.y"
                                     { (yyval.expr) = (yyvsp[0].call); }
#line 1770 "parser\\parser.cpp"
    break;

  case 73: /* primary: LPAREN expr RPAREN  */
#line 367 "parser\\parser.y"
                                     { (yyval.expr) = (yyvsp[-1].expr); }
#line 1776 "parser\\parser.cpp"
    break;


#line 1780 "parser\\parser.cpp"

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
  yytoken = yychar == TOK_YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= TOK_YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == TOK_YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = TOK_YYEMPTY;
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
  ++yynerrs;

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


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != TOK_YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 370 "parser\\parser.y"


/* yyerror is defined in src/WallMesh.cpp (legacy location). Don't duplicate. */
