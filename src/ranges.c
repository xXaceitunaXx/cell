#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "data.h"
#include "ranges.h"

typedef struct {
    size_t start_column;
    size_t end_column;
    size_t start_row;
    size_t end_row;
} range_coordinates_t;

static char *column_name(size_t column);
static char *cell_reference_from_coordinates(size_t column, size_t row);
static size_t count_digits(size_t number);
static range_coordinates_t range_coordinates(ast_node_t *range);

size_t range_length(ast_node_t *range) {
    range_coordinates_t coordinates = range_coordinates(range);
    size_t column_count;
    size_t row_count;

    if (coordinates.start_column > coordinates.end_column || coordinates.start_row > coordinates.end_row) {
        return 0;
    }

    column_count = coordinates.end_column - coordinates.start_column + 1;
    row_count = coordinates.end_row - coordinates.start_row + 1;

    return column_count * row_count;
}

bool analyze_range(ast_node_t *range) {
    range_coordinates_t coordinates = range_coordinates(range);

    if (coordinates.start_column != coordinates.end_column && coordinates.start_row != coordinates.end_row) {
        fprintf(stderr, "Error semántico: No se admiten rangos matriciales\n");
        return false;
    }

    if (coordinates.start_column > coordinates.end_column || coordinates.start_row > coordinates.end_row) {
        fprintf(stderr, "Error semántico: Inconsistencia en el acceso, mal orden\n");
        return false;
    }

    for (size_t column = coordinates.start_column; column <= coordinates.end_column; column++) {
        for (size_t row = coordinates.start_row; row <= coordinates.end_row; row++) {
            char *cell_reference = cell_reference_from_coordinates(column, row);

            if (!cell_exists(cell_reference)) {
                fprintf(stderr, "Error semántico: La celda referenciada no tiene valor asignado\n");
                free(cell_reference);
                return false;
            }

            free(cell_reference);
        }
    }

    return true;
}

double evaluate_range_sum(ast_node_t *range) {
    range_coordinates_t coordinates = range_coordinates(range);
    char *cell_reference;
    double sum = 0.0;

    // Es un incordio tener que hacer esto quizás hubiese sido mejor usar una matriz y rezar
    for (size_t column = coordinates.start_column; column <= coordinates.end_column; column++) {
        for (size_t row = coordinates.start_row; row <= coordinates.end_row; row++) {
            cell_reference = cell_reference_from_coordinates(column, row);
            sum += get_cell_value(cell_reference);
            free(cell_reference);
        }
    }

    return sum;
}

double evaluate_range_prod(ast_node_t *range) {
    range_coordinates_t coordinates = range_coordinates(range);
    char *cell_reference;
    double prod = 1.0;

    // Es un incordio tener que hacer esto quizás hubiese sido mejor usar una matriz y rezar
    for (size_t column = coordinates.start_column; column <= coordinates.end_column; column++) {
        for (size_t row = coordinates.start_row; row <= coordinates.end_row; row++) {
            cell_reference = cell_reference_from_coordinates(column, row);
            prod *= get_cell_value(cell_reference);
            free(cell_reference);
        }
    }

    return prod;
}

double evaluate_range_min(ast_node_t *range) {
    range_coordinates_t coordinates = range_coordinates(range);
    char *cell_reference;
    double min = INFINITY;
    double new_value;

    // Es un incordio tener que hacer esto quizás hubiese sido mejor usar una matriz y rezar
    for (size_t column = coordinates.start_column; column <= coordinates.end_column; column++) {
        for (size_t row = coordinates.start_row; row <= coordinates.end_row; row++) {
            cell_reference = cell_reference_from_coordinates(column, row);
            new_value = get_cell_value(cell_reference);
            min = min <= new_value ? min : new_value;
            free(cell_reference);
        }
    }

    return min;
}

double evaluate_range_max(ast_node_t *range) {
    range_coordinates_t coordinates = range_coordinates(range);
    char *cell_reference;
    double max = -INFINITY;
    double new_value;

    // Es un incordio tener que hacer esto quizás hubiese sido mejor usar una matriz y rezar
    for (size_t column = coordinates.start_column; column <= coordinates.end_column; column++) {
        for (size_t row = coordinates.start_row; row <= coordinates.end_row; row++) {
            cell_reference = cell_reference_from_coordinates(column, row);
            new_value = get_cell_value(cell_reference);
            max = max >= new_value ? max : new_value;
            free(cell_reference);
        }
    }

    return max;
}

static range_coordinates_t range_coordinates(ast_node_t *range) {
    char *left_column;
    char *right_column;
    char *left_row;
    char *right_row;
    range_coordinates_t coordinates;

    left_column = get_column(range->left->cell_reference);
    right_column = get_column(range->right->cell_reference);
    left_row = get_row(range->left->cell_reference);
    right_row = get_row(range->right->cell_reference);

    coordinates.start_column = numeric_column(left_column);
    coordinates.end_column = numeric_column(right_column);
    coordinates.start_row = numeric_row(left_row);
    coordinates.end_row = numeric_row(right_row);

    free(left_column);
    free(right_column);
    free(left_row);
    free(right_row);

    return coordinates;
}

static char *column_name(size_t column) {
    char *name;
    size_t length = 0;
    size_t value = column;

    while (value > 0) {
        value = (value - 1) / 26;
        length++;
    }

    name = malloc(length + 1);
    if (!name) {
        fprintf(stderr, "Error: Fallo al hacer malloc\n");
        exit(2);
    }

    name[length] = '\0';
    for (size_t i = length; i > 0; i--) {
        column--;
        name[i - 1] = (char) ('A' + column % 26);
        column /= 26;
    }

    return name;
}

static size_t count_digits(size_t number) {
    size_t digits = 1;

    while (number >= 10) {
        number /= 10;
        digits++;
    }

    return digits;
}

static char *cell_reference_from_coordinates(size_t column, size_t row) {
    char *column_text = column_name(column);
    char *cell_reference;
    size_t length;

    length = strlen(column_text) + count_digits(row);
    cell_reference = malloc(length + 1);
    if (!cell_reference) {
        fprintf(stderr, "Error: Fallo al hacer malloc\n");
        exit(2);
    }

    sprintf(cell_reference, "%s%zu", column_text, row);
    free(column_text);

    return cell_reference;
}
