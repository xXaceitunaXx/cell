#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#include "ast.h"

#define BUFF_SIZE 4096
#define DOCS_DIR "./docs/helpfiles/"

static void open_pager(char *name);

void help(char *name) {
    if (!function_exists(resolve_func_id(name)) && strcmp(name, "IF") != 0) {
        fprintf(stderr, "Error semántico: '%s' no es una función definida\n", name);
        return;
    }

    open_pager(name);
}

static void open_pager(char *name) {

    char path[BUFF_SIZE];
    char *pager;

    switch (fork()) {
        case -1:
            fprintf(stderr, "Error: fallo al hacer fork\n");
            exit(2);
        case 0:
            pager = getenv("PAGER");
            snprintf(path, BUFF_SIZE, DOCS_DIR"%s", name);
            execlp(pager, pager, path, NULL);
            exit(0);
        default:
            wait(NULL);
    }
}