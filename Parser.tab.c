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




/* First part of user prologue.  */
#line 1 "Parser.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/* Declaração em C sinalizando o uso de variáveis
externas oriundas de outros arquivos */
extern int yylex(); /* Chama a função do Lex para devolver prox token */
extern int yylineno; /* Rastrador de linhas */
extern char* yytext; /* Var que guarda o texto do token atual */
extern FILE *yyin;

/* Função padrão de erro Bison*/
void yyerror(const char *s);

#define HASH_SIZE 211

/* Registradores para variáveis locais: $31 até $41 */
#define LOCAL_REG_BASE  31
#define LOCAL_REG_MAX   11 

/* Registradores dedicados a parâmetros: $25 até $30 */
#define PARAM_REG_BASE  25
#define PARAM_REG_MAX    6

/* Limite de endereços definido no Intel Quartus */
#define RAM_LENGHT "256" 

/* Endereço inicial da pilha do SO ($sp e $fp) - Mem disp para o SO vai de 0 até 511 */
#define KERNEL_SP_INIT "511"

/* Salva os registradores do usuário na RAM a partir do endereço 361 no instante duma interrupção */
#define CTX_TEMP_BASE  360

/* Flag para indicar se o compilador está em modo kernel */
int kernel_mode = 0;

/* Tipos de nós na árvore sintática */
typedef enum 
{
    TYPE_PROGRAMA,
    TYPE_VAR_DECL,
    TYPE_TIPO_INT,
    TYPE_TIPO_VOID,
    TYPE_FUN_DECL,
    TYPE_PARAM,
    TYPE_PARAM_ARRAY,
    TYPE_COMPOSTO_DECL,
    TYPE_SELECAO_DECL,
    TYPE_ITERACAO_DECL,
    TYPE_RETORNO_DECL,
    TYPE_BUILTIN_OUT,
    TYPE_BUILTIN_IN,
    TYPE_EXPRESSAO_ATRIB,
    TYPE_VAR_ARRAY,
    TYPE_RELACIONAL,
    TYPE_SOMA, TYPE_SUB, TYPE_MULT, TYPE_DIV,
    TYPE_ATIVACAO,
    TYPE_ID,
    TYPE_NUM
} NodeType;

/* Estrutura de cada nó na árvore sintática */
typedef struct Node 
{
    NodeType type;
    int ival;         /* Guarda valores inteiros quando NodeType for TYPE_NUM */  
    char* sval;       /* Guarda o nome das var qnd NodeType for TYPE_ID ou o símbolo relacional qnd TYPE_RELACIONAL */  

    /* Possui 3 filhos para abranger a condição +complexa de if-else */    
    struct Node* child1;
    struct Node* child2;
    struct Node* child3;

    /* Nó irmão para lidar com listas de declarações, assim, tratando como uma lista encadeada */
    struct Node* sibling; 

    int lineno;
} Node;

/* Var global para salvar a raíz da AST */
Node* ast_root = NULL;

/* Declaração das funções da AST */
Node* create_node(NodeType type, Node* c1, Node* c2, Node* c3);
Node* create_leaf_val(NodeType type, int ival);
Node* create_leaf_id(NodeType type, char* sval);
Node* create_leaf_op(NodeType type, char* op);

typedef struct Symbol 
{
    char* name;
    char* type;                 /* "int", "void" */
    char* kind;                 /* "var", "array", "fun", "param", "param_array" */
    int lineno;
    int addr;
    int size;
    int is_global;              /* 1 se for global, 0 se for local. Útil para decidir onde alocar na memória durante a geração de código */
    int in_reg;                 /* 1 = passado via registrador $25-$30, 0 = via pilha */
    int reg_num;                /* número do registrador (25-30), -1 se in_reg == 0   */
    struct Symbol* hash_next;   /* próximo na cadeia de colisão da hash */
    struct Symbol* params;      /* para funções: cabeça da lista de parâmetros */
    struct Symbol* next_param;  /* encadear parâmetros na lista de params */
} Symbol;

typedef struct SymTable 
{
    Symbol* table[HASH_SIZE];   /* tabela hash */
    char* scope_name;           /* nome do escopo: "global", "foo", "main" */
    struct SymTable* prev;      /* escopo pai */

    int local_offset;            /* Offset para reservar o espaço na Mem para variáveis locais. Sempre negativo */    
    int param_offset;            /* Offset para reservar o espaço na Mem para parâmetros. Sempre positivo */
    int local_reg_count;         /* locais alocados em $31-$42 */
} SymTable;

SymTable* global_scope = NULL;
SymTable* all_scopes[256];
int scope_count = 0;
int block_count = 0; 

/* Variável para ativar Modo Debug */
int debug_mode = 0;

/* Protótipos */
unsigned int hash(char* key);
SymTable* create_scope(char* name, SymTable* parent);
Symbol* create_symbol(char* name, char* type, char* kind, int lineno);
void scope_insert(SymTable* scope, char* name, char* type, char* kind, int lineno);
Symbol* scope_lookup_local(SymTable* scope, char* name);
Symbol* scope_lookup(SymTable* scope, char* name);
Symbol* lookup_function(char* name);
void print_symbol_table();
void semantic_analysis(Node* root);


#line 209 "Parser.tab.c"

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

#include "Parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_T_ID = 3,                       /* T_ID  */
  YYSYMBOL_T_NUM = 4,                      /* T_NUM  */
  YYSYMBOL_T_IF = 5,                       /* "if"  */
  YYSYMBOL_T_ELSE = 6,                     /* "else"  */
  YYSYMBOL_T_INT = 7,                      /* "int"  */
  YYSYMBOL_T_RETURN = 8,                   /* "return"  */
  YYSYMBOL_T_VOID = 9,                     /* "void"  */
  YYSYMBOL_T_WHILE = 10,                   /* "while"  */
  YYSYMBOL_T_OUT = 11,                     /* "out"  */
  YYSYMBOL_T_IN = 12,                      /* "input"  */
  YYSYMBOL_T_MAIS = 13,                    /* "+"  */
  YYSYMBOL_T_MENOS = 14,                   /* "-"  */
  YYSYMBOL_T_MULT = 15,                    /* "*"  */
  YYSYMBOL_T_DIV = 16,                     /* "/"  */
  YYSYMBOL_T_MENOR = 17,                   /* "<"  */
  YYSYMBOL_T_MENORI = 18,                  /* "<="  */
  YYSYMBOL_T_MAIOR = 19,                   /* ">"  */
  YYSYMBOL_T_MAIORI = 20,                  /* ">="  */
  YYSYMBOL_T_IGUAL = 21,                   /* "=="  */
  YYSYMBOL_T_DIFE = 22,                    /* "!="  */
  YYSYMBOL_T_ATRIB = 23,                   /* "="  */
  YYSYMBOL_T_PONTOVIR = 24,                /* ";"  */
  YYSYMBOL_T_VIRGULA = 25,                 /* ","  */
  YYSYMBOL_T_APAR = 26,                    /* "("  */
  YYSYMBOL_T_FPAR = 27,                    /* ")"  */
  YYSYMBOL_T_LBRACKET = 28,                /* "["  */
  YYSYMBOL_T_RBRACKET = 29,                /* "]"  */
  YYSYMBOL_T_LBRACE = 30,                  /* "{"  */
  YYSYMBOL_T_RBRACE = 31,                  /* "}"  */
  YYSYMBOL_LOWER_THAN_ELSE = 32,           /* LOWER_THAN_ELSE  */
  YYSYMBOL_YYACCEPT = 33,                  /* $accept  */
  YYSYMBOL_programa = 34,                  /* programa  */
  YYSYMBOL_declaracao_lista = 35,          /* declaracao_lista  */
  YYSYMBOL_declaracao = 36,                /* declaracao  */
  YYSYMBOL_var_declaracao = 37,            /* var_declaracao  */
  YYSYMBOL_tipo_especificador = 38,        /* tipo_especificador  */
  YYSYMBOL_fun_declaracao = 39,            /* fun_declaracao  */
  YYSYMBOL_params = 40,                    /* params  */
  YYSYMBOL_param_lista = 41,               /* param_lista  */
  YYSYMBOL_param = 42,                     /* param  */
  YYSYMBOL_composto_decl = 43,             /* composto_decl  */
  YYSYMBOL_local_declaracoes = 44,         /* local_declaracoes  */
  YYSYMBOL_statement_lista = 45,           /* statement_lista  */
  YYSYMBOL_statement = 46,                 /* statement  */
  YYSYMBOL_expressao_decl = 47,            /* expressao_decl  */
  YYSYMBOL_selecao_decl = 48,              /* selecao_decl  */
  YYSYMBOL_iteracao_decl = 49,             /* iteracao_decl  */
  YYSYMBOL_retorno_decl = 50,              /* retorno_decl  */
  YYSYMBOL_out_decl = 51,                  /* out_decl  */
  YYSYMBOL_expressao = 52,                 /* expressao  */
  YYSYMBOL_var = 53,                       /* var  */
  YYSYMBOL_simples_expressao = 54,         /* simples_expressao  */
  YYSYMBOL_relacional = 55,                /* relacional  */
  YYSYMBOL_soma_expressao = 56,            /* soma_expressao  */
  YYSYMBOL_soma = 57,                      /* soma  */
  YYSYMBOL_termo = 58,                     /* termo  */
  YYSYMBOL_mult = 59,                      /* mult  */
  YYSYMBOL_fator = 60,                     /* fator  */
  YYSYMBOL_ativacao = 61,                  /* ativacao  */
  YYSYMBOL_args = 62,                      /* args  */
  YYSYMBOL_arg_lista = 63                  /* arg_lista  */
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
#define YYFINAL  9
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   107

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  33
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  31
/* YYNRULES -- Number of rules.  */
#define YYNRULES  66
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  111

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   287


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
      25,    26,    27,    28,    29,    30,    31,    32
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   180,   180,   189,   203,   208,   209,   217,   221,   229,
     230,   237,   247,   248,   258,   265,   273,   277,   285,   293,
     307,   311,   325,   329,   330,   331,   332,   333,   334,   338,
     339,   343,   347,   354,   361,   365,   372,   381,   385,   389,
     390,   397,   403,   407,   408,   409,   410,   411,   412,   416,
     421,   425,   426,   430,   435,   439,   440,   444,   445,   446,
     447,   448,   452,   459,   460,   464,   471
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
  "\"end of file\"", "error", "\"invalid token\"", "T_ID", "T_NUM",
  "\"if\"", "\"else\"", "\"int\"", "\"return\"", "\"void\"", "\"while\"",
  "\"out\"", "\"input\"", "\"+\"", "\"-\"", "\"*\"", "\"/\"", "\"<\"",
  "\"<=\"", "\">\"", "\">=\"", "\"==\"", "\"!=\"", "\"=\"", "\";\"",
  "\",\"", "\"(\"", "\")\"", "\"[\"", "\"]\"", "\"{\"", "\"}\"",
  "LOWER_THAN_ELSE", "$accept", "programa", "declaracao_lista",
  "declaracao", "var_declaracao", "tipo_especificador", "fun_declaracao",
  "params", "param_lista", "param", "composto_decl", "local_declaracoes",
  "statement_lista", "statement", "expressao_decl", "selecao_decl",
  "iteracao_decl", "retorno_decl", "out_decl", "expressao", "var",
  "simples_expressao", "relacional", "soma_expressao", "soma", "termo",
  "mult", "fator", "ativacao", "args", "arg_lista", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-85)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-14)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
      -3,   -85,   -85,     3,    -3,   -85,   -85,     8,   -85,   -85,
     -85,    23,   -85,    67,    16,     2,    30,    31,    21,   -85,
      50,    52,    48,    -3,    57,    54,   -85,   -85,   -85,   -85,
     -85,    -3,   -85,    79,     4,   -11,    49,   -85,    58,    36,
      59,    60,    61,   -85,    -2,   -85,   -85,   -85,   -85,   -85,
     -85,   -85,   -85,    64,    66,   -85,    51,    39,   -85,   -85,
      -2,    -2,    -2,   -85,    68,    -2,    -2,    63,    69,   -85,
      -2,   -85,   -85,   -85,   -85,   -85,   -85,   -85,   -85,    -2,
      -2,   -85,   -85,    -2,   -85,    70,    73,    62,    72,   -85,
      74,    75,   -85,   -85,   -85,   -85,    53,    39,   -85,   -85,
      -2,   -85,    33,    33,    71,   -85,    87,   -85,   -85,    33,
     -85
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     9,    10,     0,     2,     4,     5,     0,     6,     1,
       3,     0,     7,     0,     0,    10,     0,     0,    12,    15,
       0,    16,     0,     0,     0,     0,    20,    11,    14,     8,
      17,    22,    19,     0,     0,     0,    39,    60,     0,     0,
       0,     0,     0,    30,     0,    18,    24,    21,    23,    25,
      26,    27,    28,     0,    58,    38,    42,    50,    54,    59,
      64,     0,     0,    34,     0,     0,     0,     0,     0,    29,
       0,    51,    52,    43,    45,    44,    46,    47,    48,     0,
       0,    55,    56,     0,    66,     0,    63,     0,     0,    35,
       0,     0,    61,    57,    37,    58,    41,    49,    53,    62,
       0,    40,     0,     0,     0,    65,    31,    33,    36,     0,
      32
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -85,   -85,   -85,    90,    76,    19,   -85,   -85,   -85,    77,
      81,   -85,   -85,   -84,   -85,   -85,   -85,   -85,   -85,   -39,
     -27,   -85,   -85,    25,   -85,    26,   -85,    22,   -85,   -85,
     -85
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     3,     4,     5,     6,     7,     8,    17,    18,    19,
      46,    31,    34,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    79,    56,    80,    57,    83,    58,    59,    85,
      86
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      64,    36,    37,     9,     1,    68,     2,    36,    37,    38,
      42,    11,    39,    12,    40,    41,    42,    14,   106,   107,
      20,    84,    87,    88,    44,   110,    90,    91,    43,   -13,
      44,    94,    16,    21,    26,    45,    36,    37,    38,    36,
      37,    39,    16,    40,    41,    42,    23,    12,    42,    13,
      33,    14,    95,    95,    81,    82,    95,    43,    22,    44,
      63,   105,    44,    26,    71,    72,    71,    72,    73,    74,
      75,    76,    77,    78,     1,    60,    15,    61,    26,    24,
      25,    29,    35,    30,    62,    65,    66,    67,    69,    70,
      92,   101,    89,   109,    10,   108,    93,    99,   100,   102,
      28,   103,   104,    27,    96,    98,    97,    32
};

static const yytype_int8 yycheck[] =
{
      39,     3,     4,     0,     7,    44,     9,     3,     4,     5,
      12,     3,     8,    24,    10,    11,    12,    28,   102,   103,
       4,    60,    61,    62,    26,   109,    65,    66,    24,    27,
      26,    70,    13,     3,    30,    31,     3,     4,     5,     3,
       4,     8,    23,    10,    11,    12,    25,    24,    12,    26,
      31,    28,    79,    80,    15,    16,    83,    24,    27,    26,
      24,   100,    26,    30,    13,    14,    13,    14,    17,    18,
      19,    20,    21,    22,     7,    26,     9,    28,    30,    29,
      28,    24,     3,    29,    26,    26,    26,    26,    24,    23,
      27,    29,    24,     6,     4,    24,    27,    27,    25,    27,
      23,    27,    27,    22,    79,    83,    80,    31
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     7,     9,    34,    35,    36,    37,    38,    39,     0,
      36,     3,    24,    26,    28,     9,    38,    40,    41,    42,
       4,     3,    27,    25,    29,    28,    30,    43,    42,    24,
      29,    44,    37,    38,    45,     3,     3,     4,     5,     8,
      10,    11,    12,    24,    26,    31,    43,    46,    47,    48,
      49,    50,    51,    52,    53,    54,    56,    58,    60,    61,
      26,    28,    26,    24,    52,    26,    26,    26,    52,    24,
      23,    13,    14,    17,    18,    19,    20,    21,    22,    55,
      57,    15,    16,    59,    52,    62,    63,    52,    52,    24,
      52,    52,    27,    27,    52,    53,    56,    58,    60,    27,
      25,    29,    27,    27,    27,    52,    46,    46,    24,     6,
      46
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    33,    34,    35,    35,    36,    36,    37,    37,    38,
      38,    39,    40,    40,    41,    41,    42,    42,    43,    44,
      44,    45,    45,    46,    46,    46,    46,    46,    46,    47,
      47,    48,    48,    49,    50,    50,    51,    52,    52,    53,
      53,    54,    54,    55,    55,    55,    55,    55,    55,    56,
      56,    57,    57,    58,    58,    59,    59,    60,    60,    60,
      60,    60,    61,    62,    62,    63,    63
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     1,     1,     1,     3,     6,     1,
       1,     6,     1,     1,     3,     1,     2,     4,     4,     2,
       0,     2,     0,     1,     1,     1,     1,     1,     1,     2,
       1,     5,     7,     5,     2,     3,     5,     3,     1,     1,
       4,     3,     1,     1,     1,     1,     1,     1,     1,     3,
       1,     1,     1,     3,     1,     1,     1,     3,     1,     1,
       1,     3,     4,     1,     0,     3,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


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
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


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


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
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

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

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


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* programa: declaracao_lista  */
#line 181 "Parser.y"
    { 
        (yyval.node) = create_node(TYPE_PROGRAMA, (yyvsp[0].node), NULL, NULL); 
        ast_root = (yyval.node);
    }
#line 1608 "Parser.tab.c"
    break;

  case 3: /* declaracao_lista: declaracao_lista declaracao  */
#line 190 "Parser.y"
    {
        Node* head = (yyvsp[-1].node);
        if (head) 
        {
            while (head->sibling) { head = head->sibling; }
            head->sibling = (yyvsp[0].node);
            (yyval.node) = (yyvsp[-1].node);
        } 
        else 
        {
            (yyval.node) = (yyvsp[0].node);
        }
    }
#line 1626 "Parser.tab.c"
    break;

  case 4: /* declaracao_lista: declaracao  */
#line 203 "Parser.y"
                { (yyval.node) = (yyvsp[0].node); }
#line 1632 "Parser.tab.c"
    break;

  case 5: /* declaracao: var_declaracao  */
#line 208 "Parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1638 "Parser.tab.c"
    break;

  case 6: /* declaracao: fun_declaracao  */
#line 209 "Parser.y"
                    { (yyval.node) = (yyvsp[0].node); }
#line 1644 "Parser.tab.c"
    break;

  case 7: /* var_declaracao: tipo_especificador T_ID ";"  */
#line 218 "Parser.y"
    { 
        (yyval.node) = create_node(TYPE_VAR_DECL, (yyvsp[-2].node), create_leaf_id(TYPE_ID, (yyvsp[-1].id)), NULL);
    }
#line 1652 "Parser.tab.c"
    break;

  case 8: /* var_declaracao: tipo_especificador T_ID "[" T_NUM "]" ";"  */
#line 222 "Parser.y"
    {
        (yyval.node) = create_node(TYPE_VAR_DECL, (yyvsp[-5].node), create_leaf_id(TYPE_ID, (yyvsp[-4].id)), create_leaf_val(TYPE_NUM, (yyvsp[-2].ival)));
    }
#line 1660 "Parser.tab.c"
    break;

  case 9: /* tipo_especificador: "int"  */
#line 229 "Parser.y"
          { (yyval.node) = create_node(TYPE_TIPO_INT, NULL, NULL, NULL); }
#line 1666 "Parser.tab.c"
    break;

  case 10: /* tipo_especificador: "void"  */
#line 230 "Parser.y"
            { (yyval.node) = create_node(TYPE_TIPO_VOID, NULL, NULL, NULL); }
#line 1672 "Parser.tab.c"
    break;

  case 11: /* fun_declaracao: tipo_especificador T_ID "(" params ")" composto_decl  */
#line 238 "Parser.y"
    {
        Node* id_node = create_leaf_id(TYPE_ID, (yyvsp[-4].id));
        id_node->child1 = (yyvsp[-2].node);
        (yyval.node) = create_node(TYPE_FUN_DECL, (yyvsp[-5].node), id_node, (yyvsp[0].node));
    }
#line 1682 "Parser.tab.c"
    break;

  case 12: /* params: param_lista  */
#line 247 "Parser.y"
                { (yyval.node) = (yyvsp[0].node); }
#line 1688 "Parser.tab.c"
    break;

  case 13: /* params: "void"  */
#line 248 "Parser.y"
            { (yyval.node) = create_node(TYPE_TIPO_VOID, NULL, NULL, NULL); }
#line 1694 "Parser.tab.c"
    break;

  case 14: /* param_lista: param_lista "," param  */
#line 259 "Parser.y"
    {
        Node* head = (yyvsp[-2].node);
        while (head->sibling) { head = head->sibling; }
        head->sibling = (yyvsp[0].node);
        (yyval.node) = (yyvsp[-2].node);
    }
#line 1705 "Parser.tab.c"
    break;

  case 15: /* param_lista: param  */
#line 265 "Parser.y"
           { (yyval.node) = (yyvsp[0].node); }
#line 1711 "Parser.tab.c"
    break;

  case 16: /* param: tipo_especificador T_ID  */
#line 274 "Parser.y"
    { 
        (yyval.node) = create_node(TYPE_PARAM, (yyvsp[-1].node), create_leaf_id(TYPE_ID, (yyvsp[0].id)), NULL);
    }
#line 1719 "Parser.tab.c"
    break;

  case 17: /* param: tipo_especificador T_ID "[" "]"  */
#line 278 "Parser.y"
    { 
        (yyval.node) = create_node(TYPE_PARAM_ARRAY, (yyvsp[-3].node), create_leaf_id(TYPE_ID, (yyvsp[-2].id)), NULL);
    }
#line 1727 "Parser.tab.c"
    break;

  case 18: /* composto_decl: "{" local_declaracoes statement_lista "}"  */
#line 286 "Parser.y"
    { 
        (yyval.node) = create_node(TYPE_COMPOSTO_DECL, (yyvsp[-2].node), (yyvsp[-1].node), NULL);
    }
#line 1735 "Parser.tab.c"
    break;

  case 19: /* local_declaracoes: local_declaracoes var_declaracao  */
#line 294 "Parser.y"
    {
        Node* head = (yyvsp[-1].node);
        if (head) 
        {
            while (head->sibling) { head = head->sibling; }
            head->sibling = (yyvsp[0].node);
            (yyval.node) = (yyvsp[-1].node);
        } 
        else 
        {
            (yyval.node) = (yyvsp[0].node);
        }
    }
#line 1753 "Parser.tab.c"
    break;

  case 20: /* local_declaracoes: %empty  */
#line 307 "Parser.y"
     { (yyval.node) = NULL; }
#line 1759 "Parser.tab.c"
    break;

  case 21: /* statement_lista: statement_lista statement  */
#line 312 "Parser.y"
    {
        Node* head = (yyvsp[-1].node);
        if (head) 
        {
            while (head->sibling) { head = head->sibling; }
            head->sibling = (yyvsp[0].node);
            (yyval.node) = (yyvsp[-1].node);
        } 
        else 
        {
            (yyval.node) = (yyvsp[0].node);
        }
    }
#line 1777 "Parser.tab.c"
    break;

  case 22: /* statement_lista: %empty  */
#line 325 "Parser.y"
     { (yyval.node) = NULL; }
#line 1783 "Parser.tab.c"
    break;

  case 23: /* statement: expressao_decl  */
#line 329 "Parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1789 "Parser.tab.c"
    break;

  case 24: /* statement: composto_decl  */
#line 330 "Parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1795 "Parser.tab.c"
    break;

  case 25: /* statement: selecao_decl  */
#line 331 "Parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1801 "Parser.tab.c"
    break;

  case 26: /* statement: iteracao_decl  */
#line 332 "Parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1807 "Parser.tab.c"
    break;

  case 27: /* statement: retorno_decl  */
#line 333 "Parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1813 "Parser.tab.c"
    break;

  case 28: /* statement: out_decl  */
#line 334 "Parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1819 "Parser.tab.c"
    break;

  case 29: /* expressao_decl: expressao ";"  */
#line 338 "Parser.y"
                         { (yyval.node) = (yyvsp[-1].node); }
#line 1825 "Parser.tab.c"
    break;

  case 30: /* expressao_decl: ";"  */
#line 339 "Parser.y"
                { (yyval.node) = NULL; }
#line 1831 "Parser.tab.c"
    break;

  case 31: /* selecao_decl: "if" "(" expressao ")" statement  */
#line 344 "Parser.y"
    { 
        (yyval.node) = create_node(TYPE_SELECAO_DECL, (yyvsp[-2].node), (yyvsp[0].node), NULL);
    }
#line 1839 "Parser.tab.c"
    break;

  case 32: /* selecao_decl: "if" "(" expressao ")" statement "else" statement  */
#line 348 "Parser.y"
    { 
        (yyval.node) = create_node(TYPE_SELECAO_DECL, (yyvsp[-4].node), (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1847 "Parser.tab.c"
    break;

  case 33: /* iteracao_decl: "while" "(" expressao ")" statement  */
#line 355 "Parser.y"
    { 
        (yyval.node) = create_node(TYPE_ITERACAO_DECL, (yyvsp[-2].node), (yyvsp[0].node), NULL);
    }
#line 1855 "Parser.tab.c"
    break;

  case 34: /* retorno_decl: "return" ";"  */
#line 362 "Parser.y"
    { 
        (yyval.node) = create_node(TYPE_RETORNO_DECL, NULL, NULL, NULL);
    }
#line 1863 "Parser.tab.c"
    break;

  case 35: /* retorno_decl: "return" expressao ";"  */
#line 366 "Parser.y"
    { 
        (yyval.node) = create_node(TYPE_RETORNO_DECL, (yyvsp[-1].node), NULL, NULL);
    }
#line 1871 "Parser.tab.c"
    break;

  case 36: /* out_decl: "out" "(" expressao ")" ";"  */
#line 373 "Parser.y"
    {
        /* Cria um nó específico indicando que é a função de saída.
           O filho 1 (child1) guarda a expressão matemática/variável que será impressa. */
        (yyval.node) = create_node(TYPE_BUILTIN_OUT, (yyvsp[-2].node), NULL, NULL);
    }
#line 1881 "Parser.tab.c"
    break;

  case 37: /* expressao: var "=" expressao  */
#line 382 "Parser.y"
    { 
        (yyval.node) = create_node(TYPE_EXPRESSAO_ATRIB, (yyvsp[-2].node), (yyvsp[0].node), NULL);
    }
#line 1889 "Parser.tab.c"
    break;

  case 38: /* expressao: simples_expressao  */
#line 385 "Parser.y"
                       { (yyval.node) = (yyvsp[0].node); }
#line 1895 "Parser.tab.c"
    break;

  case 39: /* var: T_ID  */
#line 389 "Parser.y"
         { (yyval.node) = create_leaf_id(TYPE_ID, (yyvsp[0].id)); }
#line 1901 "Parser.tab.c"
    break;

  case 40: /* var: T_ID "[" expressao "]"  */
#line 391 "Parser.y"
    { 
        (yyval.node) = create_node(TYPE_VAR_ARRAY, create_leaf_id(TYPE_ID, (yyvsp[-3].id)), (yyvsp[-1].node), NULL);
    }
#line 1909 "Parser.tab.c"
    break;

  case 41: /* simples_expressao: soma_expressao relacional soma_expressao  */
#line 398 "Parser.y"
    { 
        (yyvsp[-1].node)->child1 = (yyvsp[-2].node);
        (yyvsp[-1].node)->child2 = (yyvsp[0].node);
        (yyval.node) = (yyvsp[-1].node); 
    }
#line 1919 "Parser.tab.c"
    break;

  case 42: /* simples_expressao: soma_expressao  */
#line 403 "Parser.y"
                    { (yyval.node) = (yyvsp[0].node); }
#line 1925 "Parser.tab.c"
    break;

  case 43: /* relacional: "<"  */
#line 407 "Parser.y"
              { (yyval.node) = create_leaf_op(TYPE_RELACIONAL, "<"); }
#line 1931 "Parser.tab.c"
    break;

  case 44: /* relacional: ">"  */
#line 408 "Parser.y"
              { (yyval.node) = create_leaf_op(TYPE_RELACIONAL, ">"); }
#line 1937 "Parser.tab.c"
    break;

  case 45: /* relacional: "<="  */
#line 409 "Parser.y"
              { (yyval.node) = create_leaf_op(TYPE_RELACIONAL, "<="); }
#line 1943 "Parser.tab.c"
    break;

  case 46: /* relacional: ">="  */
#line 410 "Parser.y"
              { (yyval.node) = create_leaf_op(TYPE_RELACIONAL, ">="); }
#line 1949 "Parser.tab.c"
    break;

  case 47: /* relacional: "=="  */
#line 411 "Parser.y"
              { (yyval.node) = create_leaf_op(TYPE_RELACIONAL, "=="); }
#line 1955 "Parser.tab.c"
    break;

  case 48: /* relacional: "!="  */
#line 412 "Parser.y"
              { (yyval.node) = create_leaf_op(TYPE_RELACIONAL, "!="); }
#line 1961 "Parser.tab.c"
    break;

  case 49: /* soma_expressao: soma_expressao soma termo  */
#line 417 "Parser.y"
    { 
        (yyval.node) = create_node((yyvsp[-1].node)->type, (yyvsp[-2].node), (yyvsp[0].node), NULL);
        free((yyvsp[-1].node)); 
    }
#line 1970 "Parser.tab.c"
    break;

  case 50: /* soma_expressao: termo  */
#line 421 "Parser.y"
           { (yyval.node) = (yyvsp[0].node); }
#line 1976 "Parser.tab.c"
    break;

  case 51: /* soma: "+"  */
#line 425 "Parser.y"
             { (yyval.node) = create_node(TYPE_SOMA, NULL, NULL, NULL); }
#line 1982 "Parser.tab.c"
    break;

  case 52: /* soma: "-"  */
#line 426 "Parser.y"
             { (yyval.node) = create_node(TYPE_SUB, NULL, NULL, NULL); }
#line 1988 "Parser.tab.c"
    break;

  case 53: /* termo: termo mult fator  */
#line 431 "Parser.y"
    { 
        (yyval.node) = create_node((yyvsp[-1].node)->type, (yyvsp[-2].node), (yyvsp[0].node), NULL);
        free((yyvsp[-1].node));
    }
#line 1997 "Parser.tab.c"
    break;

  case 54: /* termo: fator  */
#line 435 "Parser.y"
           { (yyval.node) = (yyvsp[0].node); }
#line 2003 "Parser.tab.c"
    break;

  case 55: /* mult: "*"  */
#line 439 "Parser.y"
           { (yyval.node) = create_node(TYPE_MULT, NULL, NULL, NULL); }
#line 2009 "Parser.tab.c"
    break;

  case 56: /* mult: "/"  */
#line 440 "Parser.y"
           { (yyval.node) = create_node(TYPE_DIV, NULL, NULL, NULL); }
#line 2015 "Parser.tab.c"
    break;

  case 57: /* fator: "(" expressao ")"  */
#line 444 "Parser.y"
                            { (yyval.node) = (yyvsp[-1].node); }
#line 2021 "Parser.tab.c"
    break;

  case 58: /* fator: var  */
#line 445 "Parser.y"
         { (yyval.node) = (yyvsp[0].node); }
#line 2027 "Parser.tab.c"
    break;

  case 59: /* fator: ativacao  */
#line 446 "Parser.y"
              { (yyval.node) = (yyvsp[0].node); }
#line 2033 "Parser.tab.c"
    break;

  case 60: /* fator: T_NUM  */
#line 447 "Parser.y"
           { (yyval.node) = create_leaf_val(TYPE_NUM, (yyvsp[0].ival)); }
#line 2039 "Parser.tab.c"
    break;

  case 61: /* fator: "input" "(" ")"  */
#line 448 "Parser.y"
                        { (yyval.node) = create_node(TYPE_BUILTIN_IN, NULL, NULL, NULL); }
#line 2045 "Parser.tab.c"
    break;

  case 62: /* ativacao: T_ID "(" args ")"  */
#line 453 "Parser.y"
    { 
        (yyval.node) = create_node(TYPE_ATIVACAO, create_leaf_id(TYPE_ID, (yyvsp[-3].id)), (yyvsp[-1].node), NULL);
    }
#line 2053 "Parser.tab.c"
    break;

  case 63: /* args: arg_lista  */
#line 459 "Parser.y"
              { (yyval.node) = (yyvsp[0].node); }
#line 2059 "Parser.tab.c"
    break;

  case 64: /* args: %empty  */
#line 460 "Parser.y"
     { (yyval.node) = NULL; }
#line 2065 "Parser.tab.c"
    break;

  case 65: /* arg_lista: arg_lista "," expressao  */
#line 465 "Parser.y"
    {
        Node* head = (yyvsp[-2].node);
        while (head->sibling) { head = head->sibling; }
        head->sibling = (yyvsp[0].node);
        (yyval.node) = (yyvsp[-2].node);
    }
#line 2076 "Parser.tab.c"
    break;

  case 66: /* arg_lista: expressao  */
#line 471 "Parser.y"
               { (yyval.node) = (yyvsp[0].node); }
#line 2082 "Parser.tab.c"
    break;


#line 2086 "Parser.tab.c"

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
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken};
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
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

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
                      yytoken, &yylval);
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
  if (yychar != YYEMPTY)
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
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 474 "Parser.y"

/* =========================================================================
                                FIM DA GRAMÁTICA
   ========================================================================= */

/* --- GERAÇÃO DO ARQUIVO DOT PARA VISUALIZAÇÃO DA ÁRVORE --- */
const char* get_node_label(Node* node) 
{
    switch(node->type) 
    {
        case TYPE_PROGRAMA: return "PROGRAMA";
        case TYPE_VAR_DECL: return (node->child3) ? "VAR_DECL[]" : "VAR_DECL";
        case TYPE_TIPO_INT: return "int";
        case TYPE_TIPO_VOID: return "void";
        case TYPE_FUN_DECL: return "FUN_DECL";
        case TYPE_PARAM: return "PARAM";
        case TYPE_PARAM_ARRAY: return "PARAM[]";
        case TYPE_COMPOSTO_DECL: return "BLOCO";
        case TYPE_SELECAO_DECL: return "IF";
        case TYPE_ITERACAO_DECL: return "WHILE";
        case TYPE_RETORNO_DECL: return "RETURN";
        case TYPE_EXPRESSAO_ATRIB: return "=";
        case TYPE_VAR_ARRAY: return "VAR_ARRAY";
        case TYPE_RELACIONAL: return node->sval;
        case TYPE_SOMA: return "+";
        case TYPE_SUB: return "-";
        case TYPE_MULT: return "*";
        case TYPE_DIV: return "/";
        case TYPE_ATIVACAO: return "CALL";
        case TYPE_ID: return "ID"; 
        case TYPE_NUM: return "NUM";
        case TYPE_BUILTIN_OUT: return "output";
        case TYPE_BUILTIN_IN:  return "input";
        default: return "UNKNOWN";
    }
}

void print_dot_node(Node* node, FILE* f) 
{
    if (!node) { return; }

    size_t id = (size_t)node;
    const char* label = get_node_label(node);

    if (node->type == TYPE_ID)
    {
        fprintf(f, "  node_%zu [label=\"%s\\n(%s)\", shape=ellipse, color=blue];\n", id, label, node->sval);
    }
    else if (node->type == TYPE_NUM)
    {
        fprintf(f, "  node_%zu [label=\"%s\\n(%d)\", shape=ellipse, color=green];\n", id, label, node->ival);
    }
    else
    {
        fprintf(f, "  node_%zu [label=\"%s\"];\n", id, label);
    }

    if (node->child1) 
    {
        fprintf(f, "  node_%zu -> node_%zu;\n", id, (size_t)node->child1);
        print_dot_node(node->child1, f);
    }
    if (node->child2) 
    {
        fprintf(f, "  node_%zu -> node_%zu;\n", id, (size_t)node->child2);
        print_dot_node(node->child2, f);
    }
    if (node->child3) 
    {
        fprintf(f, "  node_%zu -> node_%zu;\n", id, (size_t)node->child3);
        print_dot_node(node->child3, f);
    }

    if (node->sibling) 
    {
        fprintf(f, "  node_%zu -> node_%zu [style=dashed, constraint=false, label=\"next\"];\n", id, (size_t)node->sibling);
        print_dot_node(node->sibling, f);
    }
}

void generate_dot_file(Node* root) 
{
    FILE *f = fopen("arvore/arvore.dot", "w");
    if (!f) { printf("\n[ERROR] Erro ao criar arvore.dot\n"); return; }

    fprintf(f, "digraph AST {\n");
    fprintf(f, "  node [shape=box, fontname=\"Arial\"];\n");
    print_dot_node(root, f);
    fprintf(f, "}\n");
    fclose(f);
    printf("Arquivo 'arvore.dot' criado com sucesso.\n");
}

/* --- FUNÇÕES DA ÁRVORE --- */
Node* create_node(NodeType type, Node* c1, Node* c2, Node* c3) 
{
    Node* n = (Node*) malloc(sizeof(Node));
    if (n == NULL) { yyerror("\n[ERROR] Sem memória para criação da árvore\n"); exit(1); }
    n->type = type;
    n->ival = 0;
    n->sval = NULL;
    n->child1 = c1;
    n->child2 = c2;
    n->child3 = c3;
    n->sibling = NULL;
    n->lineno = yylineno;
    return n;
}

Node* create_leaf_val(NodeType type, int ival) 
{
    Node* n = create_node(type, NULL, NULL, NULL);
    n->ival = ival;
    return n;
}

Node* create_leaf_id(NodeType type, char* sval) 
{
    Node* n = create_node(type, NULL, NULL, NULL);
    n->sval = strdup(sval); 
    return n;
}

Node* create_leaf_op(NodeType kind, char* op) 
{
    Node* n = create_node(kind, NULL, NULL, NULL);
    n->sval = strdup(op);
    return n;
}

void print_tree(Node* node, int indent, FILE* f) 
{
    if (node == NULL) return;
    for(int i = 0; i < indent; i++) { fprintf(f, "  "); };

    switch(node->type) 
    {
        case TYPE_PROGRAMA: fprintf(f, "PROGRAMA\n"); break;
        
        case TYPE_VAR_DECL: 
            if (node->child3 != NULL) 
                fprintf(f, "VAR_DECL(ARRAY)\n");
            else 
                fprintf(f, "VAR_DECL\n");
            break; 
        case TYPE_TIPO_INT: fprintf(f, "INT\n"); break;
        case TYPE_TIPO_VOID: fprintf(f, "VOID\n"); break;
        case TYPE_FUN_DECL: fprintf(f, "FUN_DECL\n"); break;
        case TYPE_PARAM: fprintf(f, "PARAM\n"); break;
        case TYPE_PARAM_ARRAY: fprintf(f, "PARAM_ARRAY\n"); break;
        case TYPE_COMPOSTO_DECL: fprintf(f, "BLOCO\n"); break;
        case TYPE_SELECAO_DECL: fprintf(f, "IF\n"); break;
        case TYPE_ITERACAO_DECL: fprintf(f, "WHILE\n"); break;
        case TYPE_RETORNO_DECL: fprintf(f, "RETURN\n"); break;
        case TYPE_EXPRESSAO_ATRIB: fprintf(f, "=\n"); break;
        case TYPE_VAR_ARRAY: fprintf(f, "VAR_ARRAY(ACESSO)\n"); break;
        case TYPE_RELACIONAL: fprintf(f, "%s\n", node->sval); break;
        case TYPE_SOMA: fprintf(f, "+\n"); break;
        case TYPE_SUB: fprintf(f, "-\n"); break;
        case TYPE_MULT: fprintf(f, "*\n"); break;
        case TYPE_DIV: fprintf(f, "/\n"); break;
        case TYPE_ATIVACAO: fprintf(f, "CALL\n"); break;
        case TYPE_ID: fprintf(f, "ID:%s\n", node->sval); break;
        case TYPE_NUM: fprintf(f, "%d\n", node->ival); break;
        case TYPE_BUILTIN_OUT: fprintf(f, "OUTPUT\n"); break;
        case TYPE_BUILTIN_IN:  fprintf(f, "INPUT\n");  break;
        default: fprintf(f, "NodeType Desconhecido\n");
    }

    print_tree(node->child1, indent + 1, f);
    print_tree(node->child2, indent + 1, f);
    print_tree(node->child3, indent + 1, f);
    print_tree(node->sibling, indent, f);
}

void generate_txt_file(Node* root) 
{
    FILE *f = fopen("arvore/arvore.txt", "w");
    if (!f) { printf("[ERROR] Erro ao criar arvore.txt\n"); return; }

    print_tree(root, 0, f);
    fclose(f);
    printf("Arquivo 'arvore.txt' criado com sucesso.\n");
}

/* =========================================================================
   TABELA DE SÍMBOLOS — CADEIA DE ESCOPOS
   ========================================================================= */

int semantic_error_count = 0;

void semantic_error(char* msg, char* id, int lineno) 
{
    semantic_error_count++;
    if (id) { printf("[ERROR] ERRO SEMANTICO: %s '%s' - LINHA: %d\n", msg, id, lineno); }
    else    { printf("[ERROR] ERRO SEMANTICO: %s - LINHA: %d\n", msg, lineno); }
}

/* --- Var globais da Memória --- */
int next_mem_addr = 0;              /* próximo endereço livre */
char* current_func_gen = "global";  /* escopo atual na geração de código */

/* --- Hash --- */
unsigned int hash(char* key) 
{
    unsigned int h = 0;
    for (char* p = key; *p; p++)
        h = h * 65599 + *p;
    return h % HASH_SIZE;
}

/* --- Funções da tabela de símbolos --- */
/* --- Criar escopo --- */
SymTable* create_scope(char* name, SymTable* parent) 
{
    SymTable* s = (SymTable*) calloc(1, sizeof(SymTable));
    s->scope_name = strdup(name);
    s->prev = parent;

    s->local_offset = -1;    /* Começa em -1 porque o espaço reservado é logo após a referência de $fp */
                             /* Como a pilha cresce para baixo, após $fp são os endereços menores */
    
    s->param_offset = 2;     /* Começa em 2 porque $fp+0 é o próprio $fp e $fp+1 é o endereço de retorno $ra */
                             /* Os parâmetros começam a ser alocados a partir de $fp+2 */

    s->local_reg_count = 0;

    if (scope_count < 256) all_scopes[scope_count++] = s;
    return s;
}

/* --- Criar símbolo --- */
Symbol* create_symbol(char* name, char* type, char* kind, int lineno) 
{
    Symbol* s = (Symbol*) malloc(sizeof(Symbol));
    s->name       = strdup(name);
    s->type       = strdup(type);
    s->kind       = strdup(kind);
    s->lineno     = lineno;
    s->addr       = -1;
    s->size       = 1;
    s->in_reg     = 0;
    s->reg_num    = -1;
    s->hash_next  = NULL;
    s->params     = NULL;
    s->next_param = NULL;
    return s;
}

/* --- Inserir símbolo no escopo --- */
void scope_insert(SymTable* scope, char* name, char* type, char* kind, int lineno) 
{
    unsigned int h = hash(name);
    Symbol* s = create_symbol(name, type, kind, lineno);
    s->hash_next = scope->table[h];
    scope->table[h] = s;
}

/* --- Buscar SOMENTE no escopo local (não sobe a cadeia) --- */
Symbol* scope_lookup_local(SymTable* scope, char* name) 
{
    unsigned int h = hash(name);
    Symbol* s = scope->table[h];
    while (s) 
    {
        if (strcmp(s->name, name) == 0) return s;
        s = s->hash_next;
    }
    return NULL;
}

/* --- Buscar variável subindo pela cadeia (exclui funções) --- */
Symbol* scope_lookup_var(SymTable* scope, char* name) 
{
    for (SymTable* st = scope; st != NULL; st = st->prev) 
    {
        unsigned int h = hash(name);
        Symbol* s = st->table[h];
        while (s) 
        {
            if (strcmp(s->name, name) == 0 && strcmp(s->kind, "fun") != 0) 
                return s;
            s = s->hash_next;
        }
    }
    return NULL;
}

/* --- Buscar qualquer símbolo subindo pela cadeia --- */
Symbol* scope_lookup(SymTable* scope, char* name) 
{
    for (SymTable* st = scope; st != NULL; st = st->prev) 
    {
        Symbol* found = scope_lookup_local(st, name);
        if (found) return found;
    }
    return NULL;
}

/* --- Buscar função no escopo global --- */
Symbol* lookup_function(char* name) 
{
    Symbol* s = scope_lookup_local(global_scope, name);
    if (s && strcmp(s->kind, "fun") == 0) return s;
    return NULL;
}

/* --- Imprimir tabela de símbolos --- */
void print_symbol_table() 
{
    FILE *f = fopen("resultsConversor/TabelaSimbolos.txt", "w");
    if (!f) { printf("\n[ERROR] Erro ao criar TabelaSimbolos.txt\n"); return; }
    
    fprintf(f, "%-20s %-10s %-12s %-12s %-8s %s\n", "NOME", "TIPO", "ESCOPO", "CATEGORIA", "LINHA", "REGISTRADOR");
    fprintf(f, "--------------------------------------------------------------------------------------\n");
    
    for (int sc = 0; sc < scope_count; sc++) 
    {
        SymTable* scope = all_scopes[sc];
        for (int i = 0; i < HASH_SIZE; i++) 
        {
            Symbol* s = scope->table[i];
            while (s) 
            {
                fprintf(f, "%-20s %-10s %-12s %-12s %-8d %-10d\n", 
                    s->name, s->type, scope->scope_name, s->kind, s->lineno, s->reg_num);
                s = s->hash_next;
            }
        }
    }
    
    fclose(f);
    printf("Arquivo 'TabelaSimbolos.txt' Ok.\n");
}

/* --- Helpers --- */
char* get_type_from_node(Node* node) 
{
    if (node->type == TYPE_TIPO_INT)  return "int";
    if (node->type == TYPE_TIPO_VOID) return "void";
    return "unknown";
}

char* get_expression_type(Node* node, SymTable* scope) 
{
    if (!node) return "void";
    switch(node->type) 
    {
        case TYPE_NUM: return "int";
        case TYPE_ID: 
        {
            Symbol* s = scope_lookup_var(scope, node->sval);
            return s ? s->type : "unknown";
        }
        case TYPE_VAR_ARRAY: 
        {
            Symbol* s = scope_lookup_var(scope, node->child1->sval);
            return s ? s->type : "unknown";
        }
        case TYPE_ATIVACAO: 
        {
            Symbol* s = lookup_function(node->child1->sval);
            return s ? s->type : "unknown";
        }
        case TYPE_SOMA: case TYPE_SUB: case TYPE_MULT: case TYPE_DIV:
            return "int";
        default: return "int";
    }
}

int function_has_returnInt(Node* node) 
{
    if (!node) return 0;
    if (node->type == TYPE_RETORNO_DECL && node->child1 != NULL) return 1;
    if (function_has_returnInt(node->child1)) return 1;
    if (function_has_returnInt(node->child2)) return 1;
    if (function_has_returnInt(node->child3)) return 1;
    if (function_has_returnInt(node->sibling)) return 1;
    return 0;
}

int function_has_returnVoid(Node* node)
{
    if (!node) return 1;
    if (node->type == TYPE_RETORNO_DECL && node->child1 != NULL) return 0;
    if (!function_has_returnVoid(node->child1)) return 0;
    if (!function_has_returnVoid(node->child2)) return 0;
    if (!function_has_returnVoid(node->child3)) return 0;
    if (!function_has_returnVoid(node->sibling)) return 0;
    return 1;
}

/* --- Helpers para endereço --- */
int get_var_addr(char* name, char* scope) 
{
    /* Busca no escopo local */
    for (int i = scope_count - 1; i >= 0; i--) 
    {
        if (strcmp(all_scopes[i]->scope_name, scope) == 0)
        {
            Symbol* s = scope_lookup_local(all_scopes[i], name);
            if (s && s->addr >= 0 && strcmp(s->kind, "fun") != 0) 
                return s->addr;
        }
    }
    /* Busca no global */
    Symbol* s = scope_lookup_local(global_scope, name);
    if (s && s->addr >= 0 && strcmp(s->kind, "fun") != 0) 
        return s->addr;
    return -1;
}

int get_var_size(char* name, char* scope)
{
    for (int i = scope_count - 1; i >= 0; i--)
    {
        if (strcmp(all_scopes[i]->scope_name, scope) == 0)
        {
            Symbol* s = scope_lookup_local(all_scopes[i], name);
            if (s && s->addr >= 0) return s->size;
        }
    }
    Symbol* s = scope_lookup_local(global_scope, name);
    if (s && s->addr >= 0) return s->size;
    return 1;
}

Symbol* get_var_symbol(char* name, char* scope) 
{
    for (int i = scope_count - 1; i >= 0; i--) 
    {
        if (strcmp(all_scopes[i]->scope_name, scope) == 0)
        {
            Symbol* s = scope_lookup_local(all_scopes[i], name);

            if (s && strcmp(s->kind, "fun") != 0) return s; // Retorna o símbolo se for encontrado e não for função
        }
    }
    Symbol* s = scope_lookup_local(global_scope, name); // Se não encontrado no escopo local, busca no global
    if (s && strcmp(s->kind, "fun") != 0) return s;

    return NULL;    // Se não encontrado em nenhum escopo, retorna NULL
}

/* --- Análise Semântica Recursiva --- */
void analyze_node(Node* node, SymTable* current_scope) 
{
    /* Verificação de nó nulo */
    if (!node) return;

    switch(node->type) 
    {
        case TYPE_VAR_DECL: 
        {
            /* Verificações semânticas */
            char* type = get_type_from_node(node->child1);
            char* name = node->child2->sval;
            char* kind = (node->child3 != NULL) ? "array" : "var";
            
            if (strcmp(current_scope->scope_name, "global") == 0 && node->sibling == NULL)
            {
                semantic_error("Variavel declarada apos main ou main nao declarada", name, node->lineno);
            }
            else if (strcmp(type, "void") == 0) 
            {
                semantic_error("Tipo void e invalido na declaracao de variavel", name, node->lineno);
            } 
            else if (scope_lookup_local(current_scope, name) != NULL) 
            {
                semantic_error("Redeclaracao de variavel", name, node->lineno);
            } 
            else 
            {
                /* a) Define o tamanho (1 para var, N para array) */
                int size = 1;
                if (node->child3 != NULL) 
                {
                    size = node->child3->ival;
                }

                /* b) Insere a variável no escopo atual e já recupera o ponteiro */
                scope_insert(current_scope, name, type, kind, node->lineno);
                Symbol* s = scope_lookup_local(current_scope, name);
                
                /* Salva o tamanho no Symbol */
                s->size = size;

                /* c) Lógica de Endereçamento: Global x Local */
                if (strcmp(current_scope->scope_name, "global") == 0)
                {
                    /* Variável global → alocada em memória global */
                    s->addr = next_mem_addr;
                    next_mem_addr += size;
                    s->is_global = 1; 
                }
                else  
                {
                    /* variável local → alocada em registrador ou em pilha */
                    s->is_global = 0;
                    int is_arr = (strcmp(kind, "array") == 0);

                    /* Se for variável simples e houver registradores disponíveis */
                    if (!is_arr && current_scope->local_reg_count < LOCAL_REG_MAX)
                    {
                        /* variável local → registrador dedicado */
                        s->in_reg  = 1;
                        s->reg_num = LOCAL_REG_BASE + current_scope->local_reg_count;
                        s->addr = s->reg_num;
                        current_scope->local_reg_count++;
                    }
                    else
                    {
                        /* variável array ou overflow de registradores → pilha */
                        s->in_reg  = 0;
                        s->reg_num = -1;
                        current_scope->local_offset -= size;
                        s->addr = current_scope->local_offset + 1;
                    }
                }
            }
            break;
        }

        case TYPE_BUILTIN_OUT:
        {
            analyze_node(node->child1, current_scope); // Apenas verifica se a variável/conta existe e é válida
            break;
        }

        case TYPE_DIV:
        {
            /* Verifica divisão por zero em tempo de compilação (operandos constantes) */
            if (node->child2 && node->child2->type == TYPE_NUM && node->child2->ival == 0)
            {
                semantic_error("Divisao por zero detectada", NULL, node->lineno);
            }

            /* Propaga a análise para os filhos normalmente */
            analyze_node(node->child1, current_scope);
            analyze_node(node->child2, current_scope);
            break;
        }
        
        case TYPE_FUN_DECL: 
        {
            char* type = get_type_from_node(node->child1);
            char* name = node->child2->sval;
            
            /* Verificações semânticas */
            if (strcmp(name, "main") == 0)
            {
                if (node->sibling != NULL) 
                    semantic_error("A funcao main deve ser a ultima declaracao", NULL, node->lineno);

                if (strcmp(type, "void") != 0) 
                    semantic_error("A funcao main deve ser do tipo void", NULL, node->lineno);

                if (strcmp(get_type_from_node(node->child2->child1), "void") != 0)
                    semantic_error("A funcao main nao deve ter parametros", NULL, node->lineno);
            }
            else if (node->sibling == NULL) 
            {
                semantic_error("A ultima funcao declarada deve ser a main ou main nao declarada", NULL, node->lineno);
            }
            if (lookup_function(name)) 
            {
                semantic_error("Redeclaracao de funcao", name, node->lineno);
            } 
            else 
            {
                /* Inserir função no escopo global */
                scope_insert(global_scope, name, type, "fun", node->lineno);
                Symbol* fun_sym = scope_lookup_local(global_scope, name);
                
                /* Criar novo escopo para a função (prev → global) */
                SymTable* fun_scope = create_scope(name, global_scope);
                
                /* Processar parâmetros */
                Node* param_node = node->child2->child1;
                
                int reg_param_idx = 0;

                while (param_node) 
                {
                    /* Verificações semânticas para parâmetros */
                    if (param_node->type == TYPE_PARAM || param_node->type == TYPE_PARAM_ARRAY) 
                    {
                        char* p_type = get_type_from_node(param_node->child1);
                        char* p_name = param_node->child2->sval;
                        char* p_kind = (param_node->type == TYPE_PARAM_ARRAY) ? "param_array" : "param";
                        
                        if (strcmp(p_type, "void") == 0)
                        {
                            semantic_error("Tipo void e invalido na declaracao de parametro.", p_name, node->lineno);
                        }
                        else
                        {
                            /* Inserir parâmetro no escopo da função */
                            scope_insert(fun_scope, p_name, p_type, p_kind, param_node->lineno);

                            /* Recuperar o símbolo da variável localmente */
                            Symbol* param_sym = scope_lookup_local(fun_scope, p_name);
                            param_sym->is_global = 0;
                            param_sym->size      = 1;

                            if (reg_param_idx < PARAM_REG_MAX)
                            {
                                /* Parâmetro cabe num registrador dedicado */
                                param_sym->in_reg  = 1;
                                param_sym->reg_num = PARAM_REG_BASE + reg_param_idx;
                                param_sym->addr    = param_sym->reg_num; /* addr guarda o nº do reg */
                                reg_param_idx++;
                            }
                            else
                            {
                                /* Excedeu 6 parâmetros — usa pilha */
                                param_sym->in_reg  = 0;
                                param_sym->reg_num = -1;
                                param_sym->addr    = fun_scope->param_offset;
                                fun_scope->param_offset++;
                            }

                            /* Copia para lista de params da função (verificação de chamadas) */
                            Symbol* p_sym = create_symbol(p_name, p_type, p_kind, param_node->lineno);
                            p_sym->in_reg  = param_sym->in_reg;
                            p_sym->reg_num = param_sym->reg_num;

                            /* Anexa o parâmetro à lista de parâmetros da função */
                            if (fun_sym->params == NULL)
                                fun_sym->params = p_sym;
                            else {
                                /* Anexa ao final da lista de parâmetros */
                                Symbol* last = fun_sym->params;
                                while (last->next_param) last = last->next_param;
                                last->next_param = p_sym;
                            }
                        }
                    }
                    param_node = param_node->sibling;
                }
                
                /* Analisar corpo da função no novo escopo */
                analyze_node(node->child3, fun_scope);
            }
            
            if (strcmp(type, "int") == 0 && !function_has_returnInt(node->child3)) 
            {
                semantic_error("Funcao int sem retorno valido", name, node->lineno);
            }
            else if (strcmp(type, "void") == 0 && !function_has_returnVoid(node->child3))
            {
                semantic_error("Funcao void nao deve ter retorno com valor", name, node->lineno);
            }
            break;
        }

        case TYPE_ID: 
        {
            /* Verifica se a variável foi declarada em algum escopo (subindo pela cadeia) */
            Symbol* id_sym = scope_lookup_var(current_scope, node->sval);
            if (!id_sym) 
            {
                semantic_error("Variavel nao declarada", node->sval, node->lineno);
            }
            break;
        }

        case TYPE_VAR_ARRAY: 
        {
            /* Verifica se a variável foi declarada e é uma array (subindo pela cadeia) */
            Symbol* array_sym = scope_lookup_var(current_scope, node->child1->sval);
            if (!array_sym) 
            { 
                semantic_error("Variavel nao declarada", node->child1->sval, node->lineno);
            }
            break;
        }
        
        case TYPE_ATIVACAO: 
        {
            /* Verifica se a função foi declarada no escopo global */
            Symbol* funA_sym = lookup_function(node->child1->sval);
            
            if (!funA_sym)
            {
                semantic_error("Funcao nao declarada", node->child1->sval, node->lineno);
            }
            else
            {   
                /* Verifica se os argumentos da chamada são compatíveis com os parâmetros da função */
                Symbol* parm_funA_sym = funA_sym->params;
                Node* args = node->child2;
                
                /* Para cada parâmetro declarado na função, verifica o argumento correspondente na chamada */
                while (parm_funA_sym && args)
                {
                    /* Verifica se o argumento é um ID */
                    if (args->type == TYPE_ID)
                    {
                        /* Verifica se o ID do argumento é declarado e é do tipo esperado (variável ou array) subindo a cadeia */
                        Symbol* id_sym = scope_lookup_var(current_scope, args->sval);
                        
                        if (id_sym)
                        {
                            /* Verifica se o tipo do argumento é compatível com o tipo do parâmetro (variável x array) */
                            if (strcmp(id_sym->kind, "array") != 0 && 
                                strcmp(id_sym->kind, "param_array") != 0 && 
                                strcmp(parm_funA_sym->kind, "param_array") == 0)
                            {
                                /* ERRO: O parâmetro espera um array, mas o argumento é uma variável simples */
                                semantic_error("Parametro necessita ser uma array", funA_sym->name, node->lineno);
                            }
                        }
                    }
                    /* Verifica se o argumento é um acesso a array (VAR_ARRAY) */
                    else if (strcmp(parm_funA_sym->kind, "param_array") == 0)
                    {
                        semantic_error("Parametro necessita ser uma array", funA_sym->name, node->lineno);
                    }

                    /* Avança para o próximo parâmetro e argumento */
                    parm_funA_sym = parm_funA_sym->next_param;
                    args = args->sibling;
                }

                if (parm_funA_sym != NULL)
                    semantic_error("Falta de paramentros necessarios para a funcao.", funA_sym->name, node->lineno);
                if (args != NULL)
                    semantic_error("Mais paramentros do que o necessarios para a funcao.", funA_sym->name, node->lineno);
            }
            analyze_node(node->child2, current_scope);
            break;
        }

        case TYPE_EXPRESSAO_ATRIB:
        {
            /* Pega lado esquerdo e direito da expressão */
            Node* lhs = node->child1;
            Node* rhs = node->child2;

            /* Verifica se o lado direito é um ID */
            if (rhs->type == TYPE_ID)
            {
                /* Verifica se o ID do lado direito é declarado e é uma variável array ou parâmetro array (subindo pela cadeia) */
                Symbol* rhs_sym = scope_lookup_var(current_scope, rhs->sval);
                if (rhs_sym && (strcmp(rhs_sym->kind, "array") == 0 ||
                                strcmp(rhs_sym->kind, "param_array") == 0))
                {
                    /* ERRO: Atribuição tendo array no lado direito sendo um ID simples é inválida */
                    semantic_error("Atribuicao invalida: array nao pode ser usado como valor", 
                                rhs_sym->name, node->lineno);
                }
            }

            /* Verifica se o lado esquerdo é um array sendo atribuído diretamente (sem índice) */
            if (lhs->type == TYPE_ID)
            {
                Symbol* lhs_sym = scope_lookup_var(current_scope, lhs->sval);
                if (lhs_sym && (strcmp(lhs_sym->kind, "array") == 0 ||
                                strcmp(lhs_sym->kind, "param_array") == 0))
                {
                    /* ERRO: Não é permitido atribuir diretamente a um array sem índice */
                    semantic_error("Atribuicao invalida: array nao pode ser destino sem indice",
                                lhs_sym->name, node->lineno);
                }
            }

            /* Propaga análise para os filhos normalmente */
            analyze_node(lhs, current_scope);
            analyze_node(rhs, current_scope);
            break;
        }

        case TYPE_RETORNO_DECL:
        {
            /* Só valida se há expressão de retorno */
            if (node->child1)
            {
                /* Verifica se a expressão de retorno é um ID */
                if (node->child1->type == TYPE_ID)
                {
                    /* Verifica se o ID do retorno é declarado e é uma variável array ou parâmetro array (subindo pela cadeia) */
                    Symbol* ret_sym = scope_lookup_var(current_scope, node->child1->sval);
                    if (ret_sym && (strcmp(ret_sym->kind, "array") == 0 ||
                                    strcmp(ret_sym->kind, "param_array") == 0))
                    {
                        /* ERRO: return v — retornar um array diretamente é inválido */
                        semantic_error("Retorno invalido: array nao pode ser retornado por valor",
                                    ret_sym->name, node->lineno);
                    }
                }

                /* Propaga análise para a expressão de retorno */
                analyze_node(node->child1, current_scope);
            }
            break;
        }

        case TYPE_COMPOSTO_DECL:
        {
            /* Criar novo escopo para o bloco (prev → escopo atual) */
            SymTable* block_scope = create_scope(current_scope->scope_name, current_scope);

            /* O bloco herda os offsets e contagem de registradores do escopo atual para garantir continuidade na alocação */
            block_scope->local_offset = current_scope->local_offset;
            block_scope->param_offset = current_scope->param_offset;
            block_scope->local_reg_count = current_scope->local_reg_count;  

            /* Analisar o bloco no novo escopo */
            analyze_node(node->child1, block_scope);
            analyze_node(node->child2, block_scope);

            /* Após analisar o bloco, atualiza o escopo atual com os offsets e contagem de registradores do bloco para garantir continuidade na alocação */
            current_scope->local_offset = block_scope->local_offset;
            current_scope->local_reg_count = block_scope->local_reg_count;  
            break;
        }

        default:
            analyze_node(node->child1, current_scope);
            analyze_node(node->child2, current_scope);
            analyze_node(node->child3, current_scope);
    }
    analyze_node(node->sibling, current_scope);
}

/* Helper para registrar funções built-in com assinatura completa */
void register_builtin(char* name, char* ret_type, int n_params, char** param_types)
{
    scope_insert(global_scope, name, ret_type, "fun", 0);
    Symbol* fn = lookup_function(name);
    if (!fn) return;

    Symbol* last = NULL;
    for (int i = 0; i < n_params; i++)
    {
        char pname[16];
        sprintf(pname, "arg%d", i);
        Symbol* p = create_symbol(pname, param_types[i], "param", 0);
        if (!fn->params) fn->params = p;
        else             last->next_param = p;
        last = p;
    }
}

/* --- Ponto de entrada da análise semântica --- */
void semantic_analysis(Node* root) 
{
    /* Criar escopo global */
    global_scope = create_scope("global", NULL);
    
    /* Inserir funções built-in de E/S */
    scope_insert(global_scope, "input", "int", "fun", 0);
    scope_insert(global_scope, "output", "void", "fun", 0);

    char* t_int1[] = {"int"};
    char* t_int2[] = {"int", "int"};
    char* t_int3[] = {"int", "int", "int"};

    /* Controle de modo e boot */
    register_builtin("trap",         "void", 0, NULL);
    register_builtin("uprom",        "void", 0, NULL);

    /* Acesso generico a registradores (indice constante) */
    register_builtin("get_reg",      "int",  1, t_int1); /* get_reg(num_const) */
    register_builtin("set_reg",      "void", 2, t_int2); /* set_reg(num_const, val) */

    /* Troca de contexto em bloco ($1..$41 via $48) */
    register_builtin("save_context", "void", 1, t_int1); /* save_context(addr_pcb) */
    register_builtin("load_context", "void", 1, t_int1); /* load_context(addr_pcb) */

    /* Subsistema de Disco Rigido (HD) */
    register_builtin("hd_to_inst",   "void", 3, t_int3); /* hd_to_inst(trilha, setor, rom_addr) */
    register_builtin("hd_to_reg",    "int",  2, t_int2); /* hd_to_reg(trilha, setor) */
    register_builtin("reg_to_hd",    "void", 3, t_int3); /* reg_to_hd(trilha, setor, dado) */

    /* Subsistema de Display LCD */
    register_builtin("lcd_write",    "void", 2, t_int2); /* lcd_write(pos, char) */
    register_builtin("lcd_clear",    "void", 0, NULL);
    register_builtin("lcd_screen",   "void", 1, t_int1); /* lcd_screen(id_tela) */

    Symbol* out = lookup_function("output");
    if (out) 
    {
        out->params = create_symbol("x", "int", "param", 0);
    }
    
    analyze_node(root, global_scope);
    
    if (semantic_error_count == 0) printf("Semantico Ok.\n");
    else printf("Erros Semanticos encontrados: %d\n", semantic_error_count);
}

/* =========================================================================
   GERAÇÃO DE CÓDIGO INTERMEDIÁRIO
   ========================================================================= */

/* Definição da estrutura da quádrupla */
typedef struct { char *op, *arg1, *arg2, *res; } Quad;

/* Armazenamento/Infos das quádruplas */
Quad *quads = NULL; /* <- Vetor para guardar quádruplas */

int quad_count = 0; /* <- Qntd de quádruplas geradas */

int temp_count = 1; /* <- Contador de variáveis temporárias */
                    /* Começa em 1 para ser fiel ao intervalo de registradores do banco reservado para temporários */
                    /* Intervalo reservado para temporários $t1 a $t20 (total de 20 temporários) */

int lbl_count = 0;  /* <- Contador de rótulos */

/* Função para criar var temporária. Cada chamada gera: $t0, $t1, $t2, ...*/
char* new_temp() 
{ 
    char* b = malloc(16); 
    sprintf(b, "$t%d", temp_count); // Usa o número atual (ex: 1)
    
    temp_count++;                   // Prepara para a próxima chamada
    
    // Se passou do limite, dá a volta no carrossel
    if (temp_count > 20) {
        temp_count = 1;
    }
    
    return b; 
}
/* Função para criar rótulo. Cada chamada gera: L0, L1, L2, ... */
char* new_label() 
{ 
    char b[10]; sprintf(b, "L%d", lbl_count++); 
    return strdup(b); 
}

/* Função para identificar se é number */
int is_number(char* s) 
{
    if (s == NULL || strcmp(s, "-") == 0) return 0;
    int i = 0;
    if (s[0] == '-') i = 1;  /* números negativos */
    if (s[i] == '\0') return 0;
    for (; s[i]; i++) 
    {
        if (s[i] < '0' || s[i] > '9') return 0;
    }
    return 1;
}

/* Função para emitir uma quádrupla
    O que faz:

    -Aumenta o array quads em 1 posição
    -Copia as 4 strings para a nova quádrupla
    -Se algum argumento for NULL, coloca "-"
    -Incrementa o contador

    Logo:
        emit("ADD", "x", "y", "$t0");
    Gera: 
        (ADD, x, y, $t0)
 */
void emit(char *op, char *a1, char *a2, char *res) 
{
    quads = realloc(quads, (quad_count+1)*sizeof(Quad));
    quads[quad_count].op = op ? strdup(op) : NULL;
    quads[quad_count].arg1 = a1 ? strdup(a1) : "-";
    quads[quad_count].arg2 = a2 ? strdup(a2) : "-";
    quads[quad_count].res = res ? strdup(res) : "-";
    quad_count++;

    if(debug_mode){
        printf("(%s, %s, %s, %s)\n", op, a1?a1:"-", a2?a2:"-", res?res:"-");
        fflush(stdout);
    }
}

/* --- Funções da pilha --- */
void emit_push(char* reg) 
{
    emit("StoreREG", "$sp", reg, "-");  /* MEM[$sp] <= reg */
    emit("SUBI", "$sp", "$sp", "1");   /* $sp-- */
}

void emit_pop(char* reg) 
{
    emit("ADDI", "$sp", "$sp", "1");   /* $sp++ */
    emit("LoadREG", reg, "$sp", "-");  /* reg <= MEM[$sp]  */
}

/* Função para gerar código intermediário, realiza a chamada recursivamente para cada nó da AST. 
    Retorna o nome do temporário onde o resultado ficou 
*/
char* gen_code(Node* node) 
{
    /* Se nó não existe, retorna null e aviso para modo DEBUG */
    if (!node) {
        if(debug_mode){
            printf("[AVISO] gen_code tentou ler um no NULL!\n"); 
            fflush(stdout);
        }
        return "-";
    }

    // 2. Rastreador de Árvore (Mostra para onde o compilador está indo) exclusivo para modo DEBUG
    if(debug_mode){
        printf("-> Entrando no no tipo: %d\n", node->type); 
        fflush(stdout);
    }
    
    char *t1, *t2, *res, *l1, *l2, *l3;

    switch(node->type) 
    {
        /* Caso de acesso a um número */
        case TYPE_NUM: 
        { 
            res = new_temp();
            char val_str[20];
            sprintf(val_str, "%d", node->ival);

            /* Gera código para carregar o número constante em um registrador temporário */
            emit("ADDI", "$zero", res, val_str); 
            return res;
        }
        /* Caso de acesso a um identificador (variável) */
        case TYPE_ID: 
        {
            /* Recupera o símbolo da variável subindo pela cadeia de escopos */
            Symbol* s = get_var_symbol(node->sval, current_func_gen);
            
            if (s) 
            {
                char* res_reg = new_temp();
                char offset_str[16];
                sprintf(offset_str, "%d", s->addr);
                
                /* Descobre se o ID é um Array solto ou um parâmetro de array */
                int is_array = (strcmp(s->kind, "array") == 0 || strcmp(s->kind, "param_array") == 0);
                
                /* Gera código de acesso baseado na categoria do identificador (global, local em registrador, local na pilha) */
                /* 1. global */
                if (s->is_global) {
                    if (is_array) {
                        /* Se for array solto, retorna o ENDEREÇO BASE absoluto */
                        emit("ADDI", "$zero", res_reg, offset_str); 
                    } else {
                        /* Se for var normal, lê o valor da memória */
                        emit("LoadIMM", "-", res_reg, offset_str); 
                    }
                
                /* 2. local em registrador */
                } else if (s->in_reg) {
                    /* Devolve o nome do registrador de parâmetro como resposta */
                    char reg_str[8];
                    sprintf(reg_str, "$%d", s->reg_num);
                    return strdup(reg_str);
                    
                /* 3. parâmetro na pilha */
                } else if (s->addr > 0) {
                    /* Parâmetro na pilha (>6 parâmetros): lê via $fp + offset */
                    char* addr_reg = new_temp();
                    emit("ADDI", "$fp", addr_reg, offset_str);
                    emit("LW",   addr_reg, res_reg, "0");
                    
                /* 4. local na pilha (variável local ou array): lê via $fp - offset */
                } else {
                    if (is_array) {
                        /* Array local: precisa do SUBI para ter o endereço base disponível para o ADD */
                        int abs_offset = abs(s->addr);
                        char abs_str[16];
                        sprintf(abs_str, "%d", abs_offset);
                        char* addr_reg = new_temp();

                        emit("SUBI", "$fp", addr_reg, abs_str);
                        emit("ADDI", addr_reg, res_reg, "0");

                    } else {
                        /* Escalar local: LW direto com offset negativo — (LW, $fp, res, -N) */
                        char neg_str[16];
                        sprintf(neg_str, "%d", s->addr); /* s->addr já é negativo */
                        emit("LW", "$fp", res_reg, neg_str);
                    }
                }
                return res_reg;
            }
            
            printf("[ERRO CRITICO] Variavel '%s' nao declarada na leitura!\n", node->sval);
            return "-";
        }

        /* Caso das operações aritméticas e relacionais */
        case TYPE_SOMA: case TYPE_SUB: case TYPE_MULT: case TYPE_DIV: case TYPE_RELACIONAL:
            /* 1. Gera código para os filhos esquerdo e direito recursivamente. 
                  Cada um retorna o nome de onde está seu valor ("x", "5", "$t0", etc.) */

            /* Se ambos os filhos são números constantes, podemos calcular o resultado em tempo de compilação e evitar gerar código para a operação */    
            if (node->type != TYPE_RELACIONAL &&
                node->child1 && node->child1->type == TYPE_NUM &&
                node->child2 && node->child2->type == TYPE_NUM)
            {
                int v1 = node->child1->ival;
                int v2 = node->child2->ival;
                int result = 0;

                /* Calcula o resultado da operação em tempo de compilação */
                switch(node->type)
                {
                    case TYPE_SOMA: result = v1 + v2; break;
                    case TYPE_SUB:  result = v1 - v2; break;
                    case TYPE_MULT: result = v1 * v2; break;
                    case TYPE_DIV:
                        if (v2 == 0) { printf("[ERRO] Divisao por zero em tempo de compilacao!\n"); }
                        else result = v1 / v2;
                        break;
                    default: break;
                }

                /* Gera código para carregar o resultado constante em um registrador temporário */
                res = new_temp();
                char val_str[20];
                sprintf(val_str, "%d", result);
                emit("ADDI", "$zero", res, val_str);
                return res;
            }
            
            t2 = gen_code(node->child2);

            emit("SUBI", "$sp", "$sp", "1");
            emit("SW",   "$sp", t2, "0");

            t1 = gen_code(node->child1);

            char* t2Safe = new_temp();
            emit("LW",   "$sp", t2Safe, "0");
            emit("ADDI", "$sp", "$sp", "1");

            res = new_temp();               /* ← cria temporário para resultado */
            
            /* 
            Tipo R: opcode | RS | RT | RD | -
                Ex.: (ADD, rs, rt, rd) → rs + rt = rd
            Tipo I: opcode | RS | RT | immediate
                Ex.: (ADDI, rs, rt, imm) → rs + imm = rt
            Tipo J: opcode | immediate
                Ex.: (J, target) → PC = PC + 1 + target
            */

            /* 2. Decide qual operação emitir */
            char *op_str = NULL;
            if (node->type == TYPE_RELACIONAL) 
            {
                if(strcmp(node->sval, "==")==0) 
                {
                    emit("EQL", t1, t2, res);   // Emitir EQL para comparação de igualdade. 
                                                // O resultado de t1 == t2 é armazenado em res (0(falso) ou 1(verdadeiro))
                }
                else if(strcmp(node->sval, "!=")==0) 
                {
                    emit("EQL", t1, t2, res);
                    emit("SLTI", res, res, "1"); // Emitir SLTI para inverter o resultado da comparação de igualdade. 
                             
                }
                else if(strcmp(node->sval, "<")==0) 
                {
                    if (is_number(t2))
                    {
                        /* I-type: (slti, rs, rt, imm) */
                        emit("SLTI", t1, res, t2);
                    }
                    else if (is_number(t1))
                    {
                        /* Não existe slti invertido, carregar t1 */
                        char* temp = new_temp();
                        emit("ADDI", "$zero", temp, t1);
                        emit("SLT", temp, t2, res);
                    }
                    else
                    {
                        emit("SLT", t1, t2, res);
                    }
                }
                else if(strcmp(node->sval, "<=")==0) 
                {
                    /* t1 <= t2  ⟺  NOT(t2 < t1) */
                    if (is_number(t2))
                    {
                        char* temp = new_temp();
                        emit("ADDI", "$zero", temp, t2);
                        emit("SLT", temp, t1, res);
                    }
                    else if (is_number(t1))
                    {
                        char* temp = new_temp();
                        emit("ADDI", "$zero", temp, t1);
                        emit("SLT", t2, temp, res);
                    }
                    else
                    {
                        emit("SLT", t2, t1, res);
                    }
                    emit("SLTI", res, res, "1");   /* inverte: NOT */
                }
                else if(strcmp(node->sval, ">")==0) 
                {
                    /* t1 > t2  ⟺  t2 < t1 (inverte operandos) */
                    if (is_number(t1))
                    {
                        /* t2 < t1, e t1 é número → slti */
                        emit("SLTI", t2, res, t1);
                    }
                    else if (is_number(t2))
                    {
                        char* temp = new_temp();
                        emit("ADDI", "$zero", temp, t2);
                        emit("SLT", temp, t1, res);
                    }
                    else
                    {
                        emit("SLT", t2, t1, res);
                    }
                }
                else if(strcmp(node->sval, ">=")==0) 
                {
                    /* t1 >= t2  ⟺  NOT(t1 < t2) */
                    if (is_number(t2))
                    {
                        emit("SLTI", t1, res, t2);
                    }
                    else if (is_number(t1))
                    {
                        char* temp = new_temp();
                        emit("ADDI", "$zero", temp, t1);
                        emit("SLT", temp, t2, res);
                    }
                    else
                    {
                        emit("SLT", t1, t2, res);
                    }
                    emit("SLTI", res, res, "1");   /* inverte: NOT */
                }
                return res;
            } 
            else 
            {   
                switch(node->type) 
                {
                    case TYPE_SOMA: 
                    {
                        if (is_number(t2Safe)) {
                            emit("ADDI", t1, res, t2Safe);
                        }
                        else if (is_number(t1)) {
                            /* Comutatividade, inverte: (addi, rs, rt, imm) */
                            emit("ADDI", t2Safe, res, t1);
                        }
                        else {
                            /* R-type: (add, rs, rt, rd) → rd = rs + rt */
                            emit("ADD", t1, t2Safe, res);
                        }
                        return res;
                    }

                    case TYPE_SUB:
                    {
                        if (is_number(t2Safe)) {
                            emit("SUBI", t1, res, t2Safe);
                        }
                        else if (is_number(t1)) {
                            /* NÃO comutativo! Precisa carregar t1 num registrador */
                            char* temp = new_temp();
                            emit("ADDI", "$zero", temp, t1);    /* temp = 0 + t1 */
                            emit("SUB", temp, t2Safe, res);         /* res = temp - t2 */
                        }
                        else {
                            /* R-type: (sub, rs, rt, rd) → rd = rs - rt */
                            emit("SUB", t1, t2Safe, res);
                        }
                        return res;
                    }
                    case TYPE_MULT: 
                    {
                        if(debug_mode){
                            printf("[DEBUG] TYPE_MULT: Indo ler a esquerda...\n"); fflush(stdout);
                        }

                        char* res = new_temp();
                        
                        if (t1 == NULL || t2Safe == NULL) {
                            printf("[ERRO CRITICO] t1 ou t2 retornou NULL no TYPE_MULT!\n");
                            return res;
                        }

                        if (is_number(t2Safe)) {
                            char* temp = new_temp();
                            emit("ADDI", "$zero", temp, t2Safe);   /* temp = t2 (carregar número) */
                            emit("MULT", t1, temp, "-");       /* hi:lo = t1 * temp */
                        }
                        else if (is_number(t1)) {
                            char* temp = new_temp();
                            emit("ADDI", "$zero", temp, t1);   /* temp = t1 */
                            emit("MULT", temp, t2Safe, "-");       /* hi:lo = temp * t2 */
                        }
                        else {
                            emit("MULT", t1, t2Safe, "-");         /* hi:lo = t1 * t2 */
                        }
                        emit("MFLO", "-", "-", res);           /* res = lo */
                        return res;
                    } 
                    case TYPE_DIV: 
                    {
                        if (is_number(t2Safe))
                        {
                            char* temp = new_temp();
                            emit("ADDI", "$zero", temp, t2Safe);
                            emit("DIV", t1, temp, "-");
                        }
                        else if (is_number(t1))
                        {
                            char* temp = new_temp();
                            emit("ADDI", "$zero", temp, t1);
                            emit("DIV", temp, t2Safe, "-");
                        }
                        else
                        {
                            emit("DIV", t1, t2Safe, "-");
                        }
                        emit("MFLO", "-", "-", res);
                        return res;
                    }
                    default:
                        /* Se chegar aqui, é porque é um operador relacional não tratado ou um operador desconhecido. */
                        op_str = node->sval;
                        emit(op_str, t1, t2, res);
                        return res;
                }
            }

        /* Operação de atribuição */
        case TYPE_EXPRESSAO_ATRIB:
        {
            /* Gera código para o lado direito da atribuição, para garantir que o valor esteja pronto antes de tentar armazená-lo */
            char* right_val = gen_code(node->child2);

            /* pega o lado ESQUERDO */
            Node* lhs = node->child1;       
            
            /* Se lado esquerdo for uma var simples */
            if (lhs->type == TYPE_ID) 
            {
                Symbol* s = get_var_symbol(lhs->sval, current_func_gen);
                
                if (s)
                {
                    if (s->is_global) {
                        /* 1. Variável global */
                        char addr_str[16];
                        sprintf(addr_str, "%d", s->addr); 
                        emit("SW", "$zero", right_val, addr_str);
                        
                    } else if (s->in_reg) {
                        /* 2. Escalar em registrador: escreve direto */
                        char reg_str[8];
                        sprintf(reg_str, "$%d", s->reg_num);
                        emit("ADDI", right_val, reg_str, "0");

                    } else if (s->addr > 0) {
                        /* 3. Escalar parâmetro na pilha */
                        char addr_str[16];
                        sprintf(addr_str, "%d", s->addr);
                        char* addr_reg = new_temp();
                        emit("ADDI", "$fp",    addr_reg,  addr_str);
                        emit("SW",   addr_reg, right_val, "0");
                         
                    } else {
                        /* 4. Escalar local: SW direto com offset negativo — (SW, $fp, val, -N) */
                        char neg_str[16];
                        sprintf(neg_str, "%d", s->addr); /* s->addr já é negativo */
                        emit("SW", "$fp", right_val, neg_str);
                    }
                }
            }
            /* Se lado esquerdo for uma variável do tipo array, então é uma escrita em array */
            else if (lhs->type == TYPE_VAR_ARRAY) 
            {
                /* Gerar código para o índice */
                char* idx_reg = gen_code(lhs->child2);

                if (lhs->child1 == NULL || lhs->child1->sval == NULL) {
                    printf("\n[ERRO CRITICO] Array na Atribuicao e NULL\n");
                    break;
                }

                Symbol *s = get_var_symbol(lhs->child1->sval, current_func_gen);

                if (s) 
                {
                    char* addr_reg = new_temp(); // endereço final de memória

                    if (s->is_global) {
                        /* 1. ARRAY GLOBAL (O array vive no endereço absoluto s->addr) */
                        char base_str[16];
                        sprintf(base_str, "%d", s->addr);
                        
                        char* base_reg = new_temp();
                        emit("ADDI", "$zero", base_reg, base_str);
                        emit("ADD", base_reg, idx_reg, addr_reg); // addr = base + index
                        
                    } else if (s->in_reg) {
                        /* 2. ARRAY PARÂMETRO EM REGISTRADOR */
                        char reg_str[8];
                        sprintf(reg_str, "$%d", s->reg_num);
                        emit("ADD", reg_str, idx_reg, addr_reg); // addr = regN + index
                    /* ======================================================== */
                    
                    } else if (s->addr > 0) {
                        /* 2. ARRAY COMO PARÂMETRO (O parâmetro é um PONTEIRO para o array real!) */
                        char offset_str[16];
                        sprintf(offset_str, "%d", s->addr);
                        
                        /* Acha onde a variável parâmetro está salva na pilha */
                        char* ptr_loc = new_temp();
                        emit("ADDI", "$fp", ptr_loc, offset_str); // ptr_loc = $fp + offset
                        
                        /* Lê da memória o ENDEREÇO REAL do array que a main passou */
                        char* real_base = new_temp();
                        emit("LW", ptr_loc, real_base, "0");       // real_base = Mem[ptr_loc]
                        
                        /* Soma o endereço real com o índice */
                        emit("ADD", real_base, idx_reg, addr_reg); // addr = real_base + index
                        
                    } else {
                        /* 3. ARRAY LOCAL (O array vive abaixo do $fp) */
                        int abs_base = abs(s->addr);
                        char base_str[16];
                        sprintf(base_str, "%d", abs_base);
                        
                        char* base_reg = new_temp();
                        emit("SUBI", "$fp", base_reg, base_str);
                        emit("ADD", base_reg, idx_reg, addr_reg); // addr = base + index
                    }
                    
                    /* Escreve o valor da direita no endereço calculado */
                    emit("SW", addr_reg, right_val, "0"); 
                }
            }
            break;
        }

        /* Leitura de elemento de array
            Para o exemplo: y = arr[3]

            TYPE_VAR_ARRAY
            ├── child1: TYPE_ID("arr")    ← nome do array
            └── child2: TYPE_NUM(3)       ← índice
        */
        case TYPE_VAR_ARRAY:
        {
            char* idx_reg = gen_code(node->child2); /* Gera o código para o índice */
            char* res_reg = new_temp();             /* Registrador para o valor final lido */
            
            if (node->child1 == NULL || node->child1->sval == NULL) {
                printf("\n[ERRO CRITICO] Falha ao tentar ler array!\n");
                return res_reg; 
            }

            Symbol* s = get_var_symbol(node->child1->sval, current_func_gen);
            if (s) {
                char* addr_reg = new_temp();

                if (s->is_global) {
                    /* 1. ARRAY GLOBAL */
                    char base_str[16];
                    sprintf(base_str, "%d", s->addr);
                    
                    char* base_reg = new_temp();
                    emit("ADDI", "$zero", base_reg, base_str);
                    emit("ADD", base_reg, idx_reg, addr_reg);
                
                } else if (s->in_reg) {
                    /* 2. ARRAY PARÂMETRO EM REGISTRADOR
                    O registrador $regN já contém o endereço base do array.
                    Basta somar o índice — sem nenhum LW intermediário. */
                    char reg_str[8];
                    sprintf(reg_str, "$%d", s->reg_num);
                    emit("ADD", reg_str, idx_reg, addr_reg);

                } else if (s->addr > 0) {
                    /* 3. ARRAY PARÂMETRO NA PILHA (>6 parâmetros)
                    O valor na pilha É o endereço base — precisa LW para extraí-lo. */
                    char offset_str[16];
                    sprintf(offset_str, "%d", s->addr);
                    
                    char* ptr_loc   = new_temp();
                    char* real_base = new_temp();
                    emit("ADDI", "$fp",   ptr_loc,   offset_str);
                    emit("LW",   ptr_loc, real_base, "0");
                    emit("ADD",  real_base, idx_reg,  addr_reg);
                    
                } else {
                    /* Array local: SUBI obrigatório para ter base disponível no ADD */
                    int abs_base = abs(s->addr);
                    char base_str[16];
                    sprintf(base_str, "%d", abs_base);
                    char* base_reg = new_temp();
                    emit("SUBI", "$fp", base_reg, base_str);
                    emit("ADD",  base_reg, idx_reg, addr_reg);
                }

                /* Lê o conteúdo do endereço final calculado e joga na resposta */
                emit("LW", addr_reg, res_reg, "0"); 
            }
            return res_reg;
        }

        /* Declaração de variável (Simples ou Array) */
        case TYPE_VAR_DECL:
        {
            /* Endereço já foi atribuído na análise semântica */
            /* Emitir apenas comentário para debug */
            char* name = node->child2->sval;
            Symbol* s = get_var_symbol(name, current_func_gen);

            if(s)
            {
                char addr_str[16], size_str[16];
                sprintf(addr_str, "%d", s->addr);
                sprintf(size_str, "%d", s->size);
                
                if (s->is_global) {
                    /* Para variáveis globais, mostra que o endereço é absoluto */
                    emit("ALLOC_GLOB", name, size_str, addr_str);
                } else if (s->in_reg) {
                    /* Nova pseudo-instrução para variáveis em registrador */
                    char reg_str[8];
                    sprintf(reg_str, "$%d", s->reg_num);
                    emit("VAR_REG", name, size_str, reg_str);  /* ← NOVO */
                } else {
                    emit("ALLOC_LOC", name, size_str, addr_str);
                }
            }
            break;
        }

        /* Declaração de seleção (if-else) */
        case TYPE_SELECAO_DECL: 
            t1 = gen_code(node->child1);    // ← condição | Gera o código para x > 5 -> Emite: (LESS, x, 5, $t0)
            l1 = new_label();               // ← label_false (início do else; se existir)
            l2 = new_label();               // ← label_end  (fim do if-else)
        
            emit("BEQ", t1, "$zero", l1);      // Emite: (BEQ, $t1, $0, L1)
                                            // "Se $t1 é FALSO, pule para L1 (else)"
            
            gen_code(node->child2);         // bloco true | No ex.: Gera (ASSIGN, 1, -, y)
            
            if (node->child3)               // tem else?
            {
                emit("JMP", l2, "-", "-"); // (GOTO, L1, -, -)
                                            // "Pule para L1 (pular o else)"

                emit("LAB", l1, "-", "-");  // (LAB, L0, -, -)
                                            // "Aqui começa o ELSE"

                gen_code(node->child3);     // Gera: (ASSIGN, 2, -, y)
                                            // Bloco ELSE

                emit("LAB", l2, "-", "-");  // (LAB, L1, -, -)
                                            // "Aqui termina o if-else"
            } 
            else
            {
                emit("LAB", l1, "-", "-");  // label_false | Fim do if (sem else)
            }
            break;

        /* Declaração para iterações */
        case TYPE_ITERACAO_DECL:
            l1 = new_label();   // Label início do loop (condição)
            l2 = new_label();   // Label fim do loop (após o corpo)
            
            // 1. Marcar início do loop e gerar o código da condição
            emit("LAB", l1, "-", "-"); // Marcar o início do loop | Emite: (LAB, L0, -, -)
            t1 = gen_code(node->child1); // Gerar código para a condição | Emite: (LESS, x, 10, $t0)

            // 2. Testa a condição (se for falsa, pula para o fim do loop)
            emit("BEQ", t1, "$zero", l2);  // Emite: (BEQ, $t1, $0, L2)
                                       // "Se $t1 é FALSO, pule para L2 (fim do loop)" 
            
            // 3. Gerar código do CORPO do loop (x = x + 1)
            gen_code(node->child2); 

            // 4. Voltar para o início do loop
            emit("JMP", l1, "-", "-");

            // 5. Marcar o fim do loop
            emit("LAB", l2, "-", "-");
            break;

        case TYPE_FUN_DECL:
            {
                // 1. Determina o tipo de retorno da função (int ou void)
                char* typeStr = (node->child1->type == TYPE_TIPO_INT) ? "int" : "void";

                // 2. Guarda o nome da função
                char* funcName = node->child2->sval;

                char* prev_func = current_func_gen; // <- Salva o escopo anterior
                current_func_gen = funcName;        // <- Atualiza o escopo atual para a função que está sendo gerada 

                // 3. Emite o início da função (FUN, int, soma, -)
                emit("FUN", typeStr, funcName, "-");

                // 4. Imprime pseudo-instrução para os parâmetros da função
                Node* params = node->child2->child1;
                while(params) 
                {
                    if (params->type == TYPE_PARAM || params->type == TYPE_PARAM_ARRAY) 
                    {
                        char* pType = (params->child1->type == TYPE_TIPO_INT) ? "int" : "void";
                        char* pName = params->child2->sval;
                        Symbol *s = get_var_symbol(pName, current_func_gen);
                        if(s)
                        {
                            if (s->in_reg)
                            {
                                /* Ex.: (PARAM_REG, a, int, $25) */
                                char reg_str[8];
                                sprintf(reg_str, "$%d", s->reg_num);
                                emit("PARAM_REG", pName, pType, reg_str);
                            }
                            else
                            {
                                /* Ex.: (PARAM_LOC, a, int, 2) */
                                char offset_str[16];
                                sprintf(offset_str, "%d", s->addr);
                                emit("PARAM_LOC", pName, pType, offset_str);
                            }
                        }
                    }
                    params = params->sibling;
                }

                /* ----- Prólogo da função (setup de pilha) ----- */
                /* 1. Salva endereço de retorno ($31) */
                emit("SUBI", "$sp", "$sp", "1");
                emit("SW", "$sp", "$24", "0");
                
                /* 2. Salva o frame pointer anterior ($fp) */
                emit("SUBI", "$sp", "$sp", "1");
                emit("SW", "$sp", "$fp", "0");

                /* 3. Atualiza o $fp para apontar para o antigo $fp salvo */
                emit("ADDI", "$sp", "$fp", "0"); // <- Trava $fp até o fim da função. 
                                                 // $fp aponta para o local onde o $fp antigo foi salvo, e não é mais atualizado 
                                                 // durante a função. 
                                                 // Assim, mesmo com alocações de variáveis locais, $fp sempre aponta para o mesmo 
                                                 // local, facilitando acesso a parâmetros e variáveis locais por offset fixo.

                /* 4. Aloca espaço para variáveis locais */
                // Primeiro, procuramos o escopo dessa função no vetor global de escopos
                SymTable* f_scope = NULL;
                for (int i = 0; i < scope_count; i++) {
                    if (strcmp(all_scopes[i]->scope_name, funcName) == 0) {
                        f_scope = all_scopes[i];
                        break;
                    }
                }

                if (f_scope) {
                    int local_size = abs(f_scope->local_offset) - 1; // Tamanho total
                    
                    if (local_size > 0) {
                        char size_str[16];
                        sprintf(size_str, "%d", local_size);
                        
                        // Frame_Size: Informa quantos espaços na pilha estão sendo reservados para as variáveis locais daquela função
                        emit("FRAME_SIZE", funcName, size_str, "-"); 
                        
                        /* Aloca o espaço necessário para as variáveis locais subindo o $sp. */
                        emit("SUBI", "$sp", "$sp", size_str);
                    }
                }
                // Agora a pilha tem: [ parâmetros | endereço de retorno ($31) | $fp antigo | variáveis locais... ]

                // 5. Gerar código do corpo da função
                gen_code(node->child3);

                /* ----- Epílogo da função (restaurações e retorno) ----- */
                emit("LAB", strcat(funcName, "_end"), "-", "-");
                
                /* 1. Restaura $sp para apontar para o local do $fp antigo */
                emit("ADDI", "$fp", "$sp", "0");    // <- Indiretamente já desempilha o espaço das variáveis locais
                // Agora a pilha tem: [ parâmetros | endereço de retorno ($31) | $fp antigo ]                              
                        
                /* 2. Restaura $fp antigo e sobe $sp */
                emit("LW", "$sp", "$fp", "0");
                emit("ADDI", "$sp", "$sp", "1");
                
                /* 3. Restaura $ra ($31) e sobe $sp */
                char *retTemp = new_temp();
                emit("LW", "$sp", retTemp, "0");
                emit("ADDI", "$sp", "$sp", "1");
                
                /* 4. Retorna para o chamador */
                emit("JR", retTemp, "-", "-");

                emit("END", funcName, "-", "-");

                current_func_gen = prev_func; // <- Restaura escopo anterior (correção importante**)
                break;
            }
            

        // Ativação de função (chamada)
        case TYPE_ATIVACAO:
        {
            char* fname = node->child1->sval;

            /* 1. Controle direto de hardware */
            if (strcmp(fname, "trap") == 0) {
                emit("TRAP", "-", "-", "-");
                gen_code(node->sibling);
                return NULL;
            }
            if (strcmp(fname, "uprom") == 0) {
                emit("UPROM", "-", "-", "-");
                gen_code(node->sibling);
                return NULL;
            }

            /* 2. Leitura/escrita direta de registrador (indice constante) */
            if (strcmp(fname, "get_reg") == 0 && node->child2) {
                if (node->child2->type != TYPE_NUM) {
                    printf("[ERRO] get_reg exige numero de registrador constante!\n");
                    exit(1);
                }
                char reg_str[8];
                sprintf(reg_str, "$%d", node->child2->ival);
                char* r = new_temp();
                emit("ADDI", reg_str, r, "0");
                gen_code(node->sibling);
                return r;
            }
            if (strcmp(fname, "set_reg") == 0 && node->child2 && node->child2->sibling) {
                if (node->child2->type != TYPE_NUM) {
                    printf("[ERRO] set_reg exige numero de registrador constante!\n");
                    exit(1);
                }
                char reg_str[8];
                sprintf(reg_str, "$%d", node->child2->ival);
                if (node->child2->sibling->type == TYPE_NUM) {
                    char val_str[20];
                    sprintf(val_str, "%d", node->child2->sibling->ival);
                    emit("ADDI", "$zero", reg_str, val_str);
                } else {
                    char* val = gen_code(node->child2->sibling);
                    emit("ADDI", val, reg_str, "0");
                }
                gen_code(node->sibling);
                return NULL;
            }

            /* 3. Troca de contexto em bloco ($1..$41 usando $48 como base) */
            if (strcmp(fname, "save_context") == 0 && node->child2) {
                if (node->child2->type == TYPE_NUM) {
                    /* Endereco literal: carrega direto em $48 sem tocar em $1..$41 */
                    char base_str[16];
                    sprintf(base_str, "%d", node->child2->ival);
                    emit("ADDI", "$zero", "$48", base_str);
                } else {
                    char* base = gen_code(node->child2);
                    emit("ADDI", base, "$48", "0");
                }
                for (int r = 1; r <= 41; r++) {
                    char reg_str[8], off_str[8];
                    sprintf(reg_str, "$%d", r);
                    sprintf(off_str, "%d", r);
                    emit("SW", "$48", reg_str, off_str);
                }
                gen_code(node->sibling);
                return NULL;
            }
            if (strcmp(fname, "load_context") == 0 && node->child2) {
                if (node->child2->type == TYPE_NUM) {
                    char base_str[16];
                    sprintf(base_str, "%d", node->child2->ival);
                    emit("ADDI", "$zero", "$48", base_str);
                } else {
                    char* base = gen_code(node->child2);
                    emit("ADDI", base, "$48", "0");
                }
                for (int r = 1; r <= 41; r++) {
                    char reg_str[8], off_str[8];
                    sprintf(reg_str, "$%d", r);
                    sprintf(off_str, "%d", r);
                    emit("LW", "$48", reg_str, off_str);
                }
                gen_code(node->sibling);
                return NULL;
            }

            /* 4. Instrucoes de HD */
            if (strcmp(fname, "hd_to_inst") == 0 && node->child2 &&
                node->child2->sibling && node->child2->sibling->sibling) {
                char* r_trilha = gen_code(node->child2);
                char* r_setor  = gen_code(node->child2->sibling);
                char* r_rom    = gen_code(node->child2->sibling->sibling);
                emit("HDTOINST", r_trilha, r_setor, r_rom);
                gen_code(node->sibling);
                return NULL;
            }
            if (strcmp(fname, "hd_to_reg") == 0 && node->child2 && node->child2->sibling) {
                char* r_trilha = gen_code(node->child2);
                char* r_setor  = gen_code(node->child2->sibling);
                char* dest     = new_temp();
                emit("HDTOREG", r_trilha, r_setor, dest);
                gen_code(node->sibling);
                return dest;
            }
            if (strcmp(fname, "reg_to_hd") == 0 && node->child2 &&
                node->child2->sibling && node->child2->sibling->sibling) {
                char* r_trilha = gen_code(node->child2);
                char* r_setor  = gen_code(node->child2->sibling);
                char* r_dado   = gen_code(node->child2->sibling->sibling);
                emit("REGTOHD", r_trilha, r_setor, r_dado);
                gen_code(node->sibling);
                return NULL;
            }

            /* 5. Instrucoes de LCD (LCDOP: 1=write, 2=clear, 3=screen) */
            if (strcmp(fname, "lcd_write") == 0 && node->child2 && node->child2->sibling) {
                char* r_pos  = gen_code(node->child2);
                char* r_char = gen_code(node->child2->sibling);
                emit("LCDOP", r_pos, r_char, "1");
                gen_code(node->sibling);
                return NULL;
            }
            if (strcmp(fname, "lcd_clear") == 0) {
                emit("LCDOP", "$zero", "$zero", "2");
                gen_code(node->sibling);
                return NULL;
            }
            if (strcmp(fname, "lcd_screen") == 0 && node->child2) {
                char* r_id = gen_code(node->child2);
                emit("LCDOP", "$zero", r_id, "3");
                gen_code(node->sibling);
                return NULL;
            }

            /* --- Fluxo normal de chamadas de funcao C-  --- */
            Node* arg_nodes[32];
            int   arg_count = 0;

            /* Coleta os nós dos argumentos em um vetor para acesso indexado e contagem */
            Node* tmp = node->child2;

            /* O loop coleta os argumentos da chamada, armazenando os ponteiros para os nós dos argumentos em um vetor */
            while (tmp) { arg_nodes[arg_count++] = tmp; tmp = tmp->sibling; }

            /* Determina quantos argumentos vão para registradores e quantos vão para a pilha */
            int reg_args   = (arg_count <= PARAM_REG_MAX) ? arg_count : PARAM_REG_MAX;
            int stack_args = arg_count - reg_args;

            /* 1. Avalia todos os args direita→esquerda */
            char* arg_results[32];
            for (int i = arg_count - 1; i >= 0; i--)
            {
                if (arg_nodes[i]->type == TYPE_NUM && i < reg_args)
                    arg_results[i] = NULL;  
                else
                    arg_results[i] = gen_code(arg_nodes[i]);
            }

            /* 2. Salva local var regs ($31-$42) */
            SymTable* cur_scope = NULL;

            /* Acha o escopo da função atual para saber quantos registradores de variáveis locais estão em uso */
            for (int i = 0; i < scope_count; i++) {
                if (strcmp(all_scopes[i]->scope_name, current_func_gen) == 0) {
                    cur_scope = all_scopes[i]; break;
                }
            }

            /* 2.a) Salva local var regs ($31-$42) em uso neste escopo na memória */
            int n_local_regs = cur_scope ? cur_scope->local_reg_count : 0;
            for (int i = 0; i < n_local_regs; i++) {
                char reg_str[8];
                sprintf(reg_str, "$%d", LOCAL_REG_BASE + i);
                emit("SUBI", "$sp", "$sp", "1");
                emit("SW",   "$sp", reg_str, "0");
            }

            /* 2.b) Salva param regs ($25-$30) em uso neste escopo na memória */
            int n_param_saved = 0;
            int saved_param_nums[PARAM_REG_MAX];
            if (cur_scope) {
                /* Coleta e ordena por reg_num */
                for (int r = PARAM_REG_BASE; r < PARAM_REG_BASE + PARAM_REG_MAX; r++) {
                    for (int i = 0; i < HASH_SIZE; i++) {
                        Symbol* s = cur_scope->table[i];
                        while (s) {
                            if (s->in_reg && s->reg_num == r &&
                                (strcmp(s->kind, "param") == 0 ||
                                strcmp(s->kind, "param_array") == 0)) {
                                char reg_str[8];
                                sprintf(reg_str, "$%d", r);
                                emit("SUBI", "$sp", "$sp", "1");
                                emit("SW",   "$sp", reg_str, "0");
                                saved_param_nums[n_param_saved++] = r;
                            }
                            s = s->hash_next;
                        }
                    }
                }
            }

            /* 3. Empilha stack args (direita→esquerda) */
            for (int i = arg_count - 1; i >= reg_args; i--) {
                emit("SUBI", "$sp", "$sp", "1");
                emit("SW",   "$sp", arg_results[i], "0");
            }

            /* 4. move para $25-$30
                Qualquer source em param reg ($25-$30) OU local var reg ($31-$42)
                pode ser sobrescrito pela Fase 4. Copia para temp antes de mover. 
            */
            for (int i = 0; i < reg_args; i++)
            {
                if (arg_results[i] == NULL) continue; 

                char* r = arg_results[i];
                if (r[0] != '$') continue;

                /* Verifica se é um registrador dedicado (param ou local var) */
                int rnum = -1;
                if (r[1] != 't' && r[1] != 'z' && r[1] != 'v' && r[1] != 'f' && r[1] != 's')
                    rnum = atoi(r + 1);

                int is_dedicated = (rnum >= PARAM_REG_BASE && rnum < PARAM_REG_BASE + PARAM_REG_MAX)
                                || (rnum >= LOCAL_REG_BASE && rnum < LOCAL_REG_BASE + LOCAL_REG_MAX);

                if (is_dedicated) {
                    char* safe = new_temp();
                    emit("ADDI", r, safe, "0");  
                    arg_results[i] = safe;
                }
            }

            /* Move para os destinos finais */
            for (int i = 0; i < reg_args; i++) {
                char dest[8];
                sprintf(dest, "$%d", PARAM_REG_BASE + i);
                if (arg_nodes[i]->type == TYPE_NUM) {
                    char val_str[20];
                    sprintf(val_str, "%d", arg_nodes[i]->ival);
                    emit("ADDI", "$zero", dest, val_str);
                } else {
                    emit("ADDI", arg_results[i], dest, "0");
                }
            }

            /* 4.a) Emite a instrução de chamada (JAL) */
            emit("JAL", node->child1->sval, "-", "-");

            if (stack_args > 0) {
                char size_str[16];
                sprintf(size_str, "%d", stack_args);
                emit("ADDI", "$sp", "$sp", size_str);
            }

            /* 5. Caller-restore: restaura local param e var regs em ordem inversa */
            for (int i = n_param_saved - 1; i >= 0; i--) {
                char reg_str[8];
                sprintf(reg_str, "$%d", saved_param_nums[i]);
                emit("LW",   "$sp", reg_str, "0");
                emit("ADDI", "$sp", "$sp", "1");
            }

            for (int i = n_local_regs - 1; i >= 0; i--) {
                char reg_str[8];
                sprintf(reg_str, "$%d", LOCAL_REG_BASE + i);
                emit("LW",   "$sp", reg_str, "0");
                emit("ADDI", "$sp", "$sp", "1");
            }

            char* res = new_temp();
            emit("ADDI", "$v0", res, "0");
            gen_code(node->sibling);
            return res;
        }
        
        case TYPE_RETORNO_DECL:
        {
            if (node->child1) {
                // Gera o código da expressão a ser retornada
                char* t1 = gen_code(node->child1);
                
                // Copia o resultado para o $v0
                // (ADDI, t1, $v0, 0) -> $v0 = t1 + 0
                emit("ADDI", t1, "$v0", "0"); 
            }
            
            // Pula diretamente para a label final da função (o Epílogo)
            // Supondo que você criou uma variável global/estática que guarda o nome da função atual
            char end_label[50];
            sprintf(end_label, "%s_end", current_func_gen);
            emit("JMP", end_label, "-", "-");
            return NULL;
        }

        case TYPE_BUILTIN_OUT:
        {
            // 1. Gera o código da expressão e coloca o resultado num registrador (ex: $t0)
            char* val_reg = gen_code(node->child1);
            
            if (kernel_mode) {
                // Modo Kernel: acesso direto ao hardware (display de 7 segmentos)
                emit("OUT", val_reg, "-", "-");
            } else {
                // Modo Usuário: syscall SYS_OUTPUT ($50 = 2, $51 = valor)
                emit("ADDI", val_reg, "$51", "0");   // $51 = val_reg + 0 (argumento)
                emit("ADDI", "$zero", "$50", "2");   // $50 = 2 (SYS_OUTPUT)
                emit("TRAP", "-", "-", "-");         // Entrega controle ao SO
            }
            break;
        }

        case TYPE_BUILTIN_IN:
        {
            // 1. Cria um registrador temporário novinho para receber a digitação
            char* res_reg = new_temp(); 
            
            if (kernel_mode) {
                // Modo Kernel: acesso direto ao hardware (switches + Enter)
                emit("IN", "-", res_reg, "-");
            } else {
                // Modo Usuário: syscall SYS_INPUT ($50 = 1, retorno entregue pelo SO em $21)
                emit("ADDI", "$zero", "$50", "1");   // $50 = 1 (SYS_INPUT)
                emit("TRAP", "-", "-", "-");         // SO lê e grava na BCP em $21
                emit("ADDI", "$21", res_reg, "0");   // Copia $21 para o temporário seguro
            }
            
            // Retorna o registrador (ex: $t4). 
            // Assim, se for "x = input()", o TYPE_EXPRESSAO_ATRIB pega esse $t4 e dá o SW na memória!
            return res_reg; 
        }

        default:
            gen_code(node->child1);
            gen_code(node->child2);
            gen_code(node->child3);
            break;
    }
    
    // Processa o próximo comando (irmão)
    gen_code(node->sibling);
    return NULL;
}

void peephole_optimization() {
    int optimizacoes = 0;
    
    for (int i = 0; i < quad_count - 1; i++) {
        if (strcmp(quads[i].op, "DELETED") == 0) continue;

        /* 1. (ADDI A, B, 0 → ADDI B, A, 0) */
        if (strcmp(quads[i].op, "ADDI") == 0 && strcmp(quads[i].res, "0") == 0) {
            if (strcmp(quads[i+1].op, "ADDI") == 0 && strcmp(quads[i+1].res, "0") == 0) {
                if (strcmp(quads[i].arg1, quads[i+1].arg2) == 0 && 
                    strcmp(quads[i].arg2, quads[i+1].arg1) == 0) {
                    quads[i+1].op = "DELETED";
                    optimizacoes++;
                    continue;
                }
            }
        }

        /* 2. JMP seguido de JMP  */
        if (strcmp(quads[i].op, "JMP") == 0) {
            if (strcmp(quads[i+1].op, "JMP") == 0) {
                quads[i+1].op = "DELETED";
                optimizacoes++;
                continue;
            }
        }

        /* 3. Cópia transitória (ADDI A, tmp, 0 → ADDI tmp, B, 0) */
        if (strcmp(quads[i].op, "ADDI") == 0 && strcmp(quads[i].res, "0") == 0 &&
            strcmp(quads[i+1].op, "ADDI") == 0 && strcmp(quads[i+1].res, "0") == 0)
        {
            char* tmp = quads[i].arg2;

            if (strcmp(quads[i+1].arg1, tmp) == 0)
            {
                int usado_depois = 0;
                for (int j = i + 2; j < quad_count; j++) {
                    if (strcmp(quads[j].op, "DELETED") == 0) continue;
                    if (strcmp(quads[j].arg1, tmp) == 0 ||
                        strcmp(quads[j].arg2, tmp) == 0 ||
                        strcmp(quads[j].res,  tmp) == 0) {
                        usado_depois = 1; break;
                    }
                }

                if (!usado_depois) {
                    quads[i].arg2  = quads[i+1].arg2;
                    quads[i+1].op  = "DELETED";
                    optimizacoes++;
                }
            }
        }
    }

    if (debug_mode)
        printf("[OTIMIZACAO] %d instrucoes removidas pelo Peephole.\n", optimizacoes);
}

void generate_code_launcher(Node* root) 
{
    FILE *f = fopen("resultsConversor/CodigoIntermediario.txt", "w");
    if (f == NULL) { printf("Erro ao criar o arquivo CodigoIntermediario.txt\n"); return; }
    
    emit("NOP", "-", "-", "-"); /* Endereco 0: ponto de entrada */

    if (kernel_mode) {
        char base_str[16];
        sprintf(base_str, "%d", CTX_TEMP_BASE);
        emit("ADDI", "$zero", "$48", base_str);
        for (int r = 1; r <= 41; r++) {
            char reg_str[8], off_str[8];
            sprintf(reg_str, "$%d", r);
            sprintf(off_str, "%d", r);
            emit("SW", "$48", reg_str, off_str);
        }
        /* Inicializa pilha do Kernel no topo da area reservada (511) */
        emit("ADDI", "$zero", "$sp", KERNEL_SP_INIT);
        emit("ADDI", "$zero", "$fp", KERNEL_SP_INIT);
    } else {
        /* Programa de usuario comum: pilha no topo da particao (256) */
        emit("ADDI", "$zero", "$sp", RAM_LENGHT);
        emit("ADDI", "$zero", "$fp", RAM_LENGHT);
    }

    emit("JAL", "main", "-", "-");
    if (kernel_mode) {
        emit("HLT", "-", "-", "-");
    } else {
        /* Ao terminar o main(), o programa de usuario devolve o controle ao SO */
        emit("ADDI", "$zero", "$50", "0"); // $50 = 0 (SYS_EXIT)
        emit("TRAP", "-", "-", "-");
    }

    gen_code(root);
    peephole_optimization();
    
    for(int i=0; i<quad_count; i++) 
    {
        if (strcmp(quads[i].op, "DELETED") != 0) {
            fprintf(f, "(%s, %s, %s, %s)\n", quads[i].op, quads[i].arg1, quads[i].arg2, quads[i].res);
        }
    }

    fclose(f);
    printf("Arquivo 'CodigoIntermediario.txt' Ok.\n");
}

void yyerror(const char *s) 
{
    char *msg = strdup(s);
    char *unexpected = strstr(msg, "unexpected ");
    char *expecting = strstr(msg, ", expecting ");
    
    printf("ERRO SINTATICO: ");
    
    if (unexpected) 
    {
        char *token_unexp = unexpected + 11; 
        
        if (expecting) {
            *expecting = '\0';
        }
        
        printf("token inesperado '%s'", token_unexp);
        
        if (expecting) 
        {
            const char *orig_expecting = strstr(s, ", expecting ");
            if (orig_expecting) 
            {
                printf(", esperado '%s'", orig_expecting + 12);
            }
        }
    } 
    else 
    {
        printf("%s", s); 
    }
    
    printf(" - LINHA: %d\n", yylineno);
    free(msg);
}

/* --- MAIN --- */
int main(int argc, char *argv[]) 
{
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--debug") == 0) {
            debug_mode = 1;
        } else if (strcmp(argv[i], "--kernel") == 0) {
            kernel_mode = 1;
        } else {
            // assume que é o arquivo fonte
            yyin = fopen(argv[i], "r");
            if (!yyin) { perror("Erro"); return 1; }
        }
    }
    
    int parse_result = yyparse();

    if (parse_result == 0) 
    {
        printf("\n[INFO] ANALISE SINTATICA:\n");
        printf("Sintaxe OK.\n");

        printf("\n[INFO] ARVORE SINTATICA:\n");
        generate_dot_file(ast_root);
        generate_txt_file(ast_root);
        
        printf("\n[INFO] ANALISE SEMANTICA:\n");
        semantic_analysis(ast_root);
        
        printf("\n[INFO] TABELA DE SIMBOLOS:\n");
        print_symbol_table();
        
        printf("\n[INFO] CODIGO INTERMEDIARIO:\n");
        if (semantic_error_count == 0)
        {
            printf("Codigo Intermediario gerado com sucesso.\n");
            generate_code_launcher(ast_root);
        }
        else
        {
            printf("[FAIL] Codigo Intermediario abortado\n",
                semantic_error_count);
        }
    }
    return (parse_result != 0 || semantic_error_count > 0) ? 1 : 0;
}
