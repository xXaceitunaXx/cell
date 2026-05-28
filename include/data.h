#pragma once

#include <stdbool.h>
#include <stddef.h>

typedef struct
{
    char *key;
    double value;
} cell_map_t;

extern cell_map_t *grid;

double get_cell_value(const char *name);
bool cell_exists(const char *name);
void store_cell_value(const char *name, double value);

int load_data(const char *data_path);
char *get_column(const char *cell_reference);
char *get_row(const char *cell_reference);
size_t numeric_column(const char *column);
size_t numeric_row(const char *row);
