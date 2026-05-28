#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include <readline/history.h>

#include "cell.h"
#include "ast.h"
#include "data.h"

#define WELCOME "---- Bienvenido a 'cell' ----"
#define LOADED_FILE "- Fichero de datos cargado:"

typedef struct yy_buffer_state *YY_BUFFER_STATE;

extern YY_BUFFER_STATE yy_scan_bytes(const char *yybytes, int yybytes_len);
extern void yy_delete_buffer(YY_BUFFER_STATE buffer);
extern int yyparse(void);

int error_lexico = 0;

int main(int argc, char *argv[])
{
    char *fichero_datos;
    int contador_instrucciones = 1;
    char *line;
    double resultado_evaluacion;

    if (argc != 2)
    {
        fprintf(stderr, "Usage: cell <data_file>.cdf\n");
        exit(1);
    }

    fichero_datos = argv[1];

    if (load_data(fichero_datos) != 0)
    {
        fprintf(stderr, "Error al cargar datos\n");
        return EXIT_FAILURE;
    }

    printf(WELCOME"\n");
    printf(LOADED_FILE" %s\n", fichero_datos);

    while ((line = readline(">>> ")))
    {

        if (strcmp(line, "EXIT\n") == 0 || strcmp(line, "EXIT") == 0)
            break;

        if (!*line)
        {
            free(line);
            continue;
        }

        add_history(line);

        YY_BUFFER_STATE buf = yy_scan_bytes(line, (int)strlen(line));

        error_lexico = 0;

        if (yyparse() == 0 && ast_root)
        {
            if (analyze_tree(ast_root))
            {
                clear_evaluation_error();
                resultado_evaluacion = evaluate_tree(ast_root);
                if (!evaluation_failed())
                    printf("[%d] %f\n", contador_instrucciones++, resultado_evaluacion);
            }
            free_tree(ast_root);
            ast_root = NULL;
        }

        yy_delete_buffer(buf);

        free(line);
    }

    return 0;
}
