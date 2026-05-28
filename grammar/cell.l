%{
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include "cell.tab.h"   /* tokens generados por Bison */

    extern int error_lexico;
%}

%option noinput
%option nounput
%option noyywrap

/* ================== */
/* |  Definiciones  | */
/* ================== */

LETRA       [A-Z]
DIGITO      [0-9]
DIGITO_NZ   [1-9]
CELDA       {LETRA}+{DIGITO_NZ}{DIGITO}*
NATURAL     (0|{DIGITO_NZ}{DIGITO}*)
NUMERO      {NATURAL}(\.{DIGITO}+)?
BLANCO      [ \t]+

%%

{CELDA}     { /* ---- Referencia de celda ---- */
                yylval.str = strdup(yytext);
                return T_CELL;
            }

{LETRA}+{DIGITO}+  { /* posible referencia de celda pero mal formada (p.ej. A0, A01) */
                error_lexico = 1;
                fprintf(stderr, "Error léxico: referencia de celda mal formada '%s'\n", yytext);
                return YYerror;
            }

0{DIGITO}+(\.{DIGITO}+)?  {
                error_lexico = 1;
                fprintf(stderr, "Error léxico: número mal formado '%s'\n", yytext);
                return YYerror;
            }

{NUMERO}    { /* ---- Números ---- */
                yylval.num = atof(yytext);
                return T_NUM;
            }

{LETRA}+    {
                yylval.str = strdup(yytext);
                return T_FUNCTION;
            }

"="         { return T_FORMULA;     }
"?"         { return T_HELP;        }

"+"         { return T_OPR_SUM;     }
"-"         { return T_OPR_RES;     }
"*"         { return T_OPR_MUL;     }
"/"         { return T_OPR_DIV;     }

"<="        { return T_OPR_LEQ;     }
">="        { return T_OPR_GEQ;     }
"<>"        { return T_OPR_NEQ;     }
"<"         { return T_OPR_LESS;    }
">"         { return T_OPR_GREATER; }

"("         { return T_LPAR;  }
")"         { return T_RPAR;  }

","         { return T_COMMA; }
":"         { return T_COLON; }

{BLANCO}    { /* nada */ }

.           {
                error_lexico = 1;
                fprintf(stderr, "Error léxico: símbolo '%s' no reconocido\n", yytext);
                return YYerror;
            }

%%
