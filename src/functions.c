#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#include "functions.h"
#include "ranges.h"

static bool analyze_if(ast_node_t *function) {
    bool correct_semantic = true;
    if (arguments_length(function->arguments) != 3) {
        fprintf(stderr, "Error semántico: La función 'IF' esperaba 3 argumentos\n");
        return false;
    }
    if (function->arguments[0]->type != AST_BINARY) {
        fprintf(stderr, "Error semántico: La función 'IF' esperaba una comparación\n");
        return false;
    }
    if (!is_conditional_operator(function->arguments[0]->binary_op)) {
        fprintf(stderr, "Error semántico: La función 'IF' esperaba una comparación\n");
        return false;
    }
    correct_semantic &= analyze_tree(function->arguments[0]);
    correct_semantic &= analyze_tree(function->arguments[1]);
    return correct_semantic && analyze_tree(function->arguments[2]);
}

static bool analyze_arity_1(ast_node_t *function) {
    if (arguments_length(function->arguments) != 1) {
        fprintf(stderr, "Error semántico: La función '%s' esperaba un único argumento\n", function->name);
        return false;
    }
    if (function->arguments[0]->type == AST_RANGE) {
        fprintf(stderr, "Error semántico: La función '%s' no acepta rangos como argumento\n", function->name);
        return false;
    }
    return analyze_tree(function->arguments[0]);
}

static bool analyze_arity_undefined(ast_node_t *function) {
    bool correct_semantic = true;
    
    for (ptrdiff_t i = 0; i < arguments_length(function->arguments); i++) {
        ast_node_t *argument = function->arguments[i];

        if (argument->type == AST_RANGE) {
            correct_semantic &= analyze_range(argument);
        } else {
            correct_semantic &= analyze_tree(argument);
        }
    }
    return correct_semantic;
}

bool analyze_function(ast_node_t *function) {
    switch(function->function) {
        case FUNC_IF: 
            return analyze_if(function);
        case FUNC_ABS:
        case FUNC_FLOOR:
        case FUNC_CEIL:
        case FUNC_ROUND:
            return analyze_arity_1(function);
        case FUNC_SUM:
        case FUNC_AVG:
        case FUNC_MIN:
        case FUNC_MAX:
        case FUNC_COUNT:
        case FUNC_PROD:
            return analyze_arity_undefined(function);
        default:
            return true;
    }
}

double evaluate_function(ast_node_t *function) {
    switch(function->function) {
        case FUNC_SUM:
            return evaluate_sum(function);
        case FUNC_AVG:
            return evaluate_average(function);
        case FUNC_MIN:
            return evaluate_min(function);
        case FUNC_MAX:
            return evaluate_max(function);
        case FUNC_COUNT:
            return evaluate_count(function);
        case FUNC_PROD:
            return evaluate_product(function);
        case FUNC_ABS:
            return evaluate_abs(function);
        case FUNC_FLOOR:
            return evaluate_floor(function);
        case FUNC_CEIL:
            return evaluate_ceil(function);
        case FUNC_ROUND:
            return evaluate_round(function);
        case FUNC_IF:
            return evaluate_if(function);
        case FUNC_UNKNOWN:
            fprintf(stderr, "Error interno: función desconocida en evaluación\n");
            return 0.0f;
    }

    fprintf(stderr, "Error interno: función desconocida en evaluación\n");
    return 0.0f;
}

double evaluate_sum(ast_node_t *function) {
    ptrdiff_t length = arguments_length(function->arguments);
    double sum = 0.0;
    ast_node_t *argumento;

    for (ptrdiff_t i = 0; i < length; i++) {
        argumento = function->arguments[i];
        if (argumento->type == AST_RANGE) {
            sum += evaluate_range_sum(argumento);
            continue;
        }
        sum += evaluate_tree(argumento);
    }

    return sum;
}

double evaluate_average(ast_node_t *function) {
    ptrdiff_t length = arguments_length(function->arguments);
    size_t total_length = 0;
    ast_node_t *argument;
    double sum = evaluate_sum(function);
    
    for (ptrdiff_t i = 0; i < length; i++) {
        argument = function->arguments[i];
        if (argument->type == AST_RANGE)
            total_length += range_length(argument);
        else
            total_length++;
    }

    return sum/total_length;
}

double evaluate_min(ast_node_t *function) {
    ptrdiff_t length = arguments_length(function->arguments);
    ast_node_t *argument;
    double min = INFINITY;
    double new_value;
    
    for (ptrdiff_t i = 0; i < length; i++) {
        argument = function->arguments[i];
        if (argument->type == AST_RANGE)
            new_value = evaluate_range_min(argument);
        else 
            new_value = evaluate_tree(argument);

        min = min <= new_value ? min : new_value ;
    }

    return min;
}

double evaluate_max(ast_node_t *function) {
    ptrdiff_t length = arguments_length(function->arguments);
    ast_node_t *argument;
    double max = -INFINITY;
    double new_value;
    
    for (ptrdiff_t i = 0; i < length; i++) {
        argument = function->arguments[i];
        if (argument->type == AST_RANGE)
            new_value = evaluate_range_max(argument);
        else 
            new_value = evaluate_tree(argument);

        max = max >= new_value ? max : new_value ;
    }

    return max;
}

double evaluate_count(ast_node_t *function) {
    ptrdiff_t length = arguments_length(function->arguments);
    size_t total_length = 0;
    ast_node_t *argument;

    for (ptrdiff_t i = 0; i < length; i++) {
        argument = function->arguments[i];
        if (argument->type == AST_RANGE)
            total_length += range_length(argument);
        else
            total_length++;
    }

    return (double) total_length;
}

double evaluate_product(ast_node_t *function) {
    ptrdiff_t length = arguments_length(function->arguments);
    double prod = 1.0;
    ast_node_t *argument;

    for (ptrdiff_t i = 0; i < length; i++) {
        argument = function->arguments[i];
        if (argument->type == AST_RANGE) {
            prod *= evaluate_range_prod(argument);
            continue;
        }
        prod *= evaluate_tree(argument);
    }

    return prod;
}

double evaluate_abs(ast_node_t *function) {
    return fabs(evaluate_tree(function->arguments[0]));
}

double evaluate_floor(ast_node_t *function) {
    return floor(evaluate_tree(function->arguments[0]));
}

double evaluate_ceil(ast_node_t *function) {
    return ceil(evaluate_tree(function->arguments[0]));
}

double evaluate_round(ast_node_t *function) {
    return round(evaluate_tree(function->arguments[0]));
}

double evaluate_if(ast_node_t *function) {
    return evaluate_tree(function->arguments[0]) 
    ? evaluate_tree(function->arguments[1])
    : evaluate_tree(function->arguments[2]);
}
