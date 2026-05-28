#include "ast.h"

bool analyze_function(ast_node_t *function);
double evaluate_function(ast_node_t *function);

double evaluate_sum(ast_node_t *function);
double evaluate_average(ast_node_t *function);
double evaluate_min(ast_node_t *function);
double evaluate_max(ast_node_t *function);
double evaluate_count(ast_node_t *function);
double evaluate_product(ast_node_t *function);
double evaluate_abs(ast_node_t *function);
double evaluate_floor(ast_node_t *function);
double evaluate_ceil(ast_node_t *function);
double evaluate_round(ast_node_t *function);
double evaluate_if(ast_node_t *function);
