#include <stdlib.h>
#include <string.h>

#include "stb_ds.h"

#include "data.h"

cell_map_t *grid = NULL;

bool obtener_valor_celda(const char *nombre, double *valor)
{
    int indice = shgeti(grid, nombre);

    if (indice < 0)
    {
        return false;
    }

    *valor = grid[indice].value;
    return true;
}

bool existe_celda(const char *nombre)
{
    return shgeti(grid, nombre) >= 0;
}

void guardar_valor_celda(const char *nombre, double valor)
{
    shput(grid, strdup(nombre), valor);
}
