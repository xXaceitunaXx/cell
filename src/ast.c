#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "ast.h"
#include "data.h"
#include "functions.h"
#include "stb_ds.h"

static void free_arguments(ast_node_t **argument_list);
ast_node_t *ast_root = NULL;
static bool evaluation_error = false;

void clear_evaluation_error(void) {
    evaluation_error = false;
}

bool evaluation_failed(void) {
    return evaluation_error;
}

static ast_node_t *ast_node(void) {
    ast_node_t *node;
    if (!(node = (ast_node_t *) calloc(1, sizeof(ast_node_t)))) {
        fprintf(stderr, "Error: Fallo al hacer malloc\n");
        exit(2);
    }
    return node;
}

ast_node_t *new_unary_node(unary_op_t op, ast_node_t *value) {
    ast_node_t *node = ast_node();
    node->type = AST_UNARY;
    node->unary_op = op;
    node->child = value;
    return node;
}

ast_node_t *new_binary_node(binary_op_t op, ast_node_t *left, ast_node_t *right) {
    ast_node_t *node = ast_node();
    node->type = AST_BINARY;
    node->binary_op = op;
    node->left = left;
    node->right = right;
    return node;
}

ast_node_t *new_range_node(ast_node_t *start, ast_node_t *end) {
    ast_node_t *node = ast_node();
    node->type = AST_RANGE;
    node->left = start;
    node->right = end;
    return node;
}

function_id_t resolve_func_id(char *name) {

    if (strcmp(name, "SUM") == 0) {
        return FUNC_SUM;
    }

    if (strcmp(name, "AVERAGE") == 0) {
        return FUNC_AVG;
    }

    if (strcmp(name, "MIN") == 0) {
        return FUNC_MIN;
    }

    if (strcmp(name, "MAX") == 0) {
        return FUNC_MAX;
    }

    if (strcmp(name, "COUNT") == 0) {
        return FUNC_COUNT;
    }

    if (strcmp(name, "PRODUCT") == 0) {
        return FUNC_PROD;
    }

    if (strcmp(name, "ABS") == 0) {
        return FUNC_ABS;
    }

    if (strcmp(name, "FLOOR") == 0) {
        return FUNC_FLOOR;
    }

    if (strcmp(name, "CEIL") == 0) {
        return FUNC_CEIL;
    }

    if (strcmp(name, "ROUND") == 0) {
        return FUNC_ROUND;
    }

    if (strcmp(name, "IF") == 0) {
        return FUNC_IF;
    }

    return FUNC_UNKNOWN;
}

ast_node_t *new_function_node(char *name, ast_node_t **arguments) {
    ast_node_t *node = ast_node();
    node->type = AST_FUNCTION;
    node->function = resolve_func_id(name);
    node->name = name;
    node->arguments = arguments;
    return node;
}

ast_node_t *new_cell_node(char *cell_reference) {
    ast_node_t *node = ast_node();
    node->type = AST_CELL;
    node->cell_reference = cell_reference;
    return node;
}

ast_node_t *new_value_node(double value) {
    ast_node_t *node = ast_node();
    node->type = AST_VALUE;
    node->value = value;
    return node;
}

ast_node_t **new_arguments(void) {
    return NULL;
}

// El puntero a puntero a puntero es necesario por que arrput trabaja con punteros
// al array dinámico, y el array dinámico es un array de punteros xd
void add_argument(ast_node_t ***argument_list, ast_node_t *argument) {
    arrput(*argument_list, argument);
}

ptrdiff_t arguments_length(ast_node_t **argument_list) {
    return stbds_arrlen(argument_list);
}

static void free_arguments(ast_node_t **argument_list) {
    for (ptrdiff_t i = 0; i < arrlen(argument_list); i++) {
        free_tree(argument_list[i]);
    }

    arrfree(argument_list);
}

void free_tree(ast_node_t *tree) {
    if (tree == NULL) { // Por si acaso
        return;
    }

    switch (tree->type) {
    case AST_UNARY:
        free_tree(tree->child);
        break;

    case AST_BINARY:
    case AST_RANGE:
        free_tree(tree->left);
        free_tree(tree->right);
        break;

    case AST_FUNCTION:
        free_arguments(tree->arguments);
        free(tree->name);
        break;

    case AST_CELL:
        free(tree->cell_reference);
        break;

    case AST_VALUE:
        break;

    default:
        fprintf(stderr, "Error interno: tipo de nodo AST desconocido\n"
                        "Como hemos llegado a aquí? XD\n");
        exit(2);
    }

    free(tree);
}

bool is_conditional_operator(binary_op_t op) {
    return op == BINARY_EQL
        || op == BINARY_GTR
        || op == BINARY_LES
        || op == BINARY_GEQ
        || op == BINARY_LEQ
        || op == BINARY_NEQ;
}

bool function_exists(function_id_t func) {
    return func != FUNC_UNKNOWN;
}

bool analyze_tree(ast_node_t *tree) {
    bool correct_semantic = true;

    switch(tree->type) {
        case AST_CELL:
            if (!cell_exists(tree->cell_reference)) {
                fprintf(stderr, "Error semántico: La celda referenciada no tiene valor asignado\n");
                return false;
            }
            return true;
        case AST_VALUE:
            return true;
        case AST_UNARY:
            return correct_semantic && analyze_tree(tree->child);
        case AST_BINARY:
            correct_semantic &= analyze_tree(tree->left);
            return correct_semantic && analyze_tree(tree->right);
        case AST_FUNCTION:
            if (tree->function == FUNC_UNKNOWN) {
                fprintf(stderr, "Error semántico: '%s' no es una función definida\n", tree->name);
                return false;
            }
            return analyze_function(tree);
        case AST_RANGE: // Los rangos solo los trato en la función de analyze_function(), por lo que nunca llega un nodo aquí salvo que esté mal
            fprintf(stderr, "Error semántico: Los rangos solo se pueden usar como argumentos de funciones\n");
            return false;
    }

    return correct_semantic;
}

double evaluate_tree(ast_node_t *tree) {
    if (tree == NULL) {
        fprintf(stderr, "Error interno: árbol AST nulo en evaluación\n");
        exit(2);
    }

    switch (tree->type) {
        case AST_VALUE:
            return tree->value;

        case AST_CELL:
            return get_cell_value(tree->cell_reference);

        case AST_UNARY:
            switch (tree->unary_op) {
                case UNARY_NEG:
                    return -evaluate_tree(tree->child);
            }
            break;

        case AST_BINARY:
            switch (tree->binary_op) {
                case BINARY_SUM:
                    return evaluate_tree(tree->left) + evaluate_tree(tree->right);
                case BINARY_RES:
                    return evaluate_tree(tree->left) - evaluate_tree(tree->right);
                case BINARY_MUL:
                    return evaluate_tree(tree->left) * evaluate_tree(tree->right);
                case BINARY_DIV: {
                    double divisor = evaluate_tree(tree->right);
                    if (divisor == 0.0) {
                        fprintf(stderr, "Error semántico: División entre cero\n");
                        evaluation_error = true;
                        return 0.0;
                    }
                    return evaluate_tree(tree->left) / divisor;
                }
                case BINARY_EQL:
                    return evaluate_tree(tree->left) == evaluate_tree(tree->right);
                case BINARY_GTR:
                    return evaluate_tree(tree->left) > evaluate_tree(tree->right);
                case BINARY_LES:
                    return evaluate_tree(tree->left) < evaluate_tree(tree->right);
                case BINARY_GEQ:
                    return evaluate_tree(tree->left) >= evaluate_tree(tree->right);
                case BINARY_LEQ:
                    return evaluate_tree(tree->left) <= evaluate_tree(tree->right);
                case BINARY_NEQ:
                    return evaluate_tree(tree->left) != evaluate_tree(tree->right);
            }
            break;

        case AST_FUNCTION:
            return evaluate_function(tree);

        case AST_RANGE:
            fprintf(stderr, "Error interno: rango inesperado en evaluación\n");
            evaluation_error = true;
            return 0.0;
    }

    fprintf(stderr, "Error interno: tipo de nodo AST desconocido en evaluación\n");
    exit(2);
}
