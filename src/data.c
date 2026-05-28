#include <ctype.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data.h"
#include "stb_ds.h"

#define BUFF_SIZE 4096

#define CELL_REGEX "^[A-Z]+[1-9][0-9]*$"
#define VALUE_REGEX "^-?(0|[1-9][0-9]*)(\\.[0-9]+)?$"
#define ENTRY_REGEX "^([^ \n]+) ([^ \n]+)\n$"
#define BASE 26

cell_map_t *grid = NULL;

double get_cell_value(const char *name)
{
    int index = shgeti(grid, name);

    if (index < 0)
    {
        fprintf(stderr, "Error interno: celda inexistente en evaluación\n");
        exit(2);
    }

    return grid[index].value;
}

bool cell_exists(const char *name)
{
    return shgeti(grid, name) >= 0;
}

void store_cell_value(const char *name, double value)
{
    shput(grid, strdup(name), value);
}

static int empty_entry(const char *line)
{
    while (*line)
        if (!isspace((unsigned char)*line++))
            return 0;
    return 1;
}

int load_data(const char *data_path)
{
    FILE *file;
    regex_t entry_regex, cell_regex, value_regex;
    regmatch_t matches[3];
    char line[BUFF_SIZE];
    int line_counter = 1;

    if (!(file = fopen(data_path, "r")))
    {
        fprintf(stderr, "No existe el fichero %s\n", data_path);
        return 1;
    }

    if (regcomp(&entry_regex, ENTRY_REGEX, REG_EXTENDED) != 0 ||
        regcomp(&cell_regex, CELL_REGEX, REG_EXTENDED) != 0 ||
        regcomp(&value_regex, VALUE_REGEX, REG_EXTENDED) != 0)
    {
        fprintf(stderr, "Error interno al compilar expresiones regulares\n");
        fclose(file);
        return 1;
    }

    while (fgets(line, sizeof line, file))
    {
        if (empty_entry(line))
        {
            fprintf(stderr, "[linea %d] Línea vacía o compuesta exclusivamente de caracteres de escape/control\n", line_counter);
            regfree(&value_regex);
            regfree(&cell_regex);
            regfree(&entry_regex);
            fclose(file);
            return 1;
        }

        if (regexec(&entry_regex, line, 3, matches, 0) != 0)
        {
            fprintf(stderr, "[linea %d] Error de sintaxis: Se esperaban 2 tokens <CELDA VALOR>\n", line_counter);
            regfree(&value_regex);
            regfree(&cell_regex);
            regfree(&entry_regex);
            fclose(file);
            return 1;
        }

        line[matches[1].rm_eo] = '\0';
        line[matches[2].rm_eo] = '\0';

        char *cell = line + matches[1].rm_so;
        char *value = line + matches[2].rm_so;

        if (regexec(&cell_regex, cell, 0, NULL, 0) != 0)
        {
            fprintf(stderr, "[linea %d] Referencia a celda inválida: '%s' no cumple el formato requerido\n",
                    line_counter, cell);
            regfree(&value_regex);
            regfree(&cell_regex);
            regfree(&entry_regex);
            fclose(file);
            return 1;
        }

        if (regexec(&value_regex, value, 0, NULL, 0) != 0)
        {
            fprintf(stderr, "[linea %d] Tipo de dato inválido: El valor '%s' no pertenece al dominio de los números reales\n",
                    line_counter, value);
            regfree(&value_regex);
            regfree(&cell_regex);
            regfree(&entry_regex);
            fclose(file);
            return 1;
        }

        if (cell_exists(cell))
        {
            fprintf(stderr, "[linea %d] Redefinición de celda: El identificador '%s' ya fue inicializado\n",
                    line_counter, cell);
            regfree(&value_regex);
            regfree(&cell_regex);
            regfree(&entry_regex);
            fclose(file);
            return 1;
        }

        store_cell_value(cell, atof(value));
        ++line_counter;
    }

    if (line_counter == 1)
    {
        fprintf(stderr, "El archivo de entrada está vacío\n");
        regfree(&value_regex);
        regfree(&cell_regex);
        regfree(&entry_regex);
        fclose(file);
        return 1;
    }

    regfree(&value_regex);
    regfree(&cell_regex);
    regfree(&entry_regex);
    fclose(file);
    return 0;
}

char *get_column(const char *cell_reference) {
    size_t column_length = 0;
    while (isalpha((unsigned char) cell_reference[column_length]))
        column_length++;

    char *column = malloc(column_length + 1);
    if (!column) {
        fprintf(stderr, "Error: Fallo al hacer malloc\n");
        exit(2);
    }

    memcpy(column, cell_reference, column_length);
    column[column_length] = '\0';

    return column;
}

char *get_row(const char *cell_reference) {
    size_t column_length = 0;
    size_t reference_length = strlen(cell_reference);

    while (isalpha((unsigned char) cell_reference[column_length]))
        column_length++;

    size_t row_length = reference_length - column_length;
    char *row = malloc(row_length + 1);
    if (!row) {
        fprintf(stderr, "Error: Fallo al hacer malloc\n");
        exit(2);
    }

    memcpy(row, cell_reference + column_length, row_length);
    row[row_length] = '\0';

    return row;
}

size_t numeric_column(const char *column) {
    size_t result = 0;
    size_t column_length = strlen(column);

    for (size_t i = 0; i < column_length; i++)
        result = result * BASE + (column[i] - 'A' + 1);

    return result;
}

size_t numeric_row(const char *row) {
    return strtoull(row, NULL, 10);
}
