#pragma once

#include <stdbool.h>
#include <stddef.h>

#include "ast.h"

bool analyze_range(ast_node_t *range);
size_t range_length(ast_node_t *range);

double evaluate_range_sum(ast_node_t *range);
double evaluate_range_prod(ast_node_t *range);
double evaluate_range_min(ast_node_t *range);
double evaluate_range_max(ast_node_t *range);
