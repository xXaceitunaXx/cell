%{
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    #include "cell.h"
    #include "help.h"

    int yylex(void);
    void yyerror(const char *s);
%}

%union {
    double num;
    char *str;
    ast_node_t *node;
    ast_node_t **arg_list;
    binary_op_t bin_op;
}

%code requires {
    #include "ast.h"
}

/* ----Delimitadores y separadores ---- */
%token T_LPAR        /* ( */
%token T_RPAR        /* ) */
%token T_COMMA       /* , */
%token T_COLON       /* : */

/* ---- Símbolo inicial de fórmula ---- */
%token T_FORMULA     /* = que abre una fórmula */
%token T_HELP        /* ? */

/* ---- Literales con valor semántico ---- */
%token <num> T_NUM   /* número entero o real sin signo: 0, 3.14 */
%token <str> T_CELL  /* referencia de celda: A1, BC10, AA15 */

/* ---- Operadores aritméticos ---- */
%token T_OPR_SUM     /* + */
%token T_OPR_RES     /* - */
%token T_OPR_MUL     /* * */
%token T_OPR_DIV     /* / */

/* ---- Operadores relacionales ---- */
%token T_OPR_LESS    /* < */
%token T_OPR_GREATER /* > */
%token T_OPR_LEQ     /* <= */
%token T_OPR_GEQ     /* >= */
%token T_OPR_NEQ     /* <> */

%token <str> T_FUNCTION

%define parse.error custom

%type <node> S EXPR ARIT FACT TERM FUNC RANGO ARG_ITEM
%type <bin_op> OP_REL OP_ADD OP_MUL
%type <arg_list> ARG

%%

S : T_FORMULA EXPR                  { ast_root = $2; }
  | T_HELP T_FUNCTION               { help($2); }
  ;

EXPR : EXPR OP_REL ARIT             { $$ = new_binary_node($2, $1, $3); }
     | ARIT                         { $$ = $1; }
     ;

ARIT : ARIT OP_ADD FACT             { $$ = new_binary_node($2, $1, $3); }
     | FACT                         { $$ = $1; }
     ;

FACT : FACT OP_MUL TERM             { $$ = new_binary_node($2, $1, $3); }
     | TERM                         { $$ = $1; }
     ;

TERM : T_LPAR EXPR T_RPAR           { $$ = $2; }
     | T_OPR_RES TERM               { $$ = new_unary_node(UNARY_NEG, $2); }
     | FUNC                         { $$ = $1; }
     | RANGO                        { $$ = $1; }
     | T_CELL                       { $$ = new_cell_node($1); }
     | T_NUM                        { $$ = new_value_node($1); }
     ;

FUNC : T_FUNCTION T_LPAR ARG T_RPAR { $$ = new_function_node($1, $3); }
     ;

ARG : ARG_ITEM                      {
                                        $$ = new_arguments();
                                        add_argument(&$$, $1);
                                    }
    | ARG T_COMMA ARG_ITEM          {
                                        $$ = $1;
                                        add_argument(&$$, $3);
                                    }
    ;

ARG_ITEM : EXPR                     { $$ = $1; }
         ;

RANGO : T_CELL T_COLON T_CELL       { $$ = new_range_node(new_cell_node($1), new_cell_node($3)); }
      ;

OP_REL : T_OPR_LESS                 { $$ = BINARY_LES; }
       | T_OPR_GREATER              { $$ = BINARY_GTR; }
       | T_OPR_LEQ                  { $$ = BINARY_LEQ; }
       | T_OPR_GEQ                  { $$ = BINARY_GEQ; }
       | T_OPR_NEQ                  { $$ = BINARY_NEQ; }
       | T_FORMULA                  { $$ = BINARY_EQL; }
       ;

OP_ADD : T_OPR_SUM                  { $$ = BINARY_SUM; }
       | T_OPR_RES                  { $$ = BINARY_RES; }
       ;

OP_MUL : T_OPR_MUL                  { $$ = BINARY_MUL; }
       | T_OPR_DIV                  { $$ = BINARY_DIV; }
       ;

%%

static int expected_contains(yysymbol_kind_t expected[], int n, yysymbol_kind_t token) {
    for (int i = 0; i < n; i++) {
        if (expected[i] == token) {
            return 1;
        }
    }
    return 0;
}

static int is_expression_start(yysymbol_kind_t token) {
    return token == YYSYMBOL_T_LPAR
        || token == YYSYMBOL_T_CELL
        || token == YYSYMBOL_T_NUM
        || token == YYSYMBOL_T_FUNCTION;
}

static int expected_expression_start(yysymbol_kind_t expected[], int n) {
    return expected_contains(expected, n, YYSYMBOL_T_LPAR)
        && expected_contains(expected, n, YYSYMBOL_T_CELL)
        && expected_contains(expected, n, YYSYMBOL_T_NUM);
}

int yyreport_syntax_error(const yypcontext_t *ctx) {

    const char *mensaje;
    yysymbol_kind_t expected[YYNTOKENS];
    int n = yypcontext_expected_tokens(ctx, expected, YYNTOKENS);
    yysymbol_kind_t got = yypcontext_token(ctx);

    if (n == 2 && expected[0] == YYSYMBOL_T_FORMULA && expected[1] == YYSYMBOL_T_HELP) {
        mensaje = "Consulta desconocida, se esperaba '=' o '?'";
    } else if (n == 1 && expected[0] == YYSYMBOL_T_LPAR) {
        mensaje = "Se esperaba '(' tras la función";
    } else if (is_expression_start(got)) {
        mensaje = "Falta un operador entre expresiones";
    } else if (got == YYSYMBOL_T_COMMA) {
        mensaje = "Coma mal situada, se esperaba una expresión antes o después de ','";
    } else if (got == YYSYMBOL_T_RPAR
            && YY_ACCESSING_SYMBOL(*ctx->yyssp) == YYSYMBOL_T_COMMA) {
        mensaje = "Coma mal situada, no puede aparecer justo antes de ')'";
    } else if (n > 0 && expected[0] == YYSYMBOL_T_RPAR) {
        mensaje = "Paréntesis desbalanceados, se esperaba ')'";
    } else if (got == YYSYMBOL_T_COLON
            || (n == 1 && expected[0] == YYSYMBOL_T_CELL)) {
        mensaje = "Incorrecto formato de rango, se esperaba <CELDA:CELDA>";
    } else if (expected_expression_start(expected, n)) {
        mensaje = "Expresión incompleta, se esperaba un número, una celda, una función o '('";
    } else if (YY_ACCESSING_SYMBOL(*ctx->yyssp) == YYSYMBOL_T_HELP) {
        mensaje = "Se esperaba un identificador de función para mostrar la ayuda";
    } else {
        mensaje = "Error de sintaxis no específico";
    }

    fprintf(stderr, "Error de sintaxis: %s\n", mensaje);
    return 0;
}

void yyerror(const char *s) {
    if (!error_lexico) {
        fprintf(stderr, "Error de sintaxis: %s\n", s);
    }
}
