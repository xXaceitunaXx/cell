#pragma once

#include <stdbool.h>
#include <stddef.h>

typedef struct ast_node ast_node_t;

extern ast_node_t *ast_root;

typedef enum {
    UNARY_NEG,
} unary_op_t;

typedef enum {
    BINARY_SUM,
    BINARY_RES,
    BINARY_MUL,
    BINARY_DIV,

    BINARY_EQL,
    BINARY_GTR,
    BINARY_LES,
    BINARY_GEQ,
    BINARY_LEQ,
    BINARY_NEQ
} binary_op_t;

typedef enum {
    FUNC_SUM,
    FUNC_AVG,
    FUNC_MIN,
    FUNC_MAX,
    FUNC_COUNT,
    FUNC_PROD,
    FUNC_ABS,
    FUNC_FLOOR,
    FUNC_CEIL,
    FUNC_ROUND,
    FUNC_IF,
    FUNC_UNKNOWN
} function_id_t;

typedef enum {
    AST_UNARY,
    AST_BINARY,
    AST_FUNCTION,
    AST_RANGE,
    AST_CELL,
    AST_VALUE
} ast_type_t;

struct ast_node {
    ast_type_t type;

    // Unario
    ast_node_t *child;
    unary_op_t unary_op;

    // Binario (rango es un nodo binario)
    ast_node_t *left;
    ast_node_t *right;
    binary_op_t binary_op;

    // Función (SUM, MIN, ABS)
    ast_node_t **arguments;
    function_id_t function;
    char *name;

    // Celda
    char *cell_reference;

    // Valor
    double value;
};

ast_node_t* new_unary_node(unary_op_t op, ast_node_t *value);
ast_node_t* new_binary_node(binary_op_t op, ast_node_t *left, ast_node_t *right);
ast_node_t* new_range_node(ast_node_t *start, ast_node_t *end);
ast_node_t* new_function_node(char *name, ast_node_t **arguments);
ast_node_t* new_cell_node(char *cell_reference);
ast_node_t* new_value_node(double value);

ast_node_t **new_arguments(void);
void add_argument(ast_node_t ***argument_list, ast_node_t *argument);
ptrdiff_t arguments_length(ast_node_t **argument_list);

bool is_conditional_operator(binary_op_t op);
function_id_t resolve_func_id(char *name);
bool function_exists(function_id_t func);
bool analyze_tree(ast_node_t *tree);
double evaluate_tree(ast_node_t *tree);
void clear_evaluation_error(void);
bool evaluation_failed(void);
void print_tree(ast_node_t *tree);
void free_tree(ast_node_t *tree);
