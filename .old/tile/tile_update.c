/*
** EPITECH PROJECT, 2026
** tile_update.c
** File description:
** Function to update a tile
*/
#include <SFML/Graphics.h>
#include "main.h"
#include "world/contracts.h"
#include "world/grid.h"
#include "world/tile.h"

int tile_update(grid_t *grid, tile_t *tile)
{
    sfVertex *vertex;

    (void)grid;
    for (int i = 0; i < 4; i++) {
        vertex = sfVertexArray_getVertex(tile->skeleton, i);
        vertex->position = tile->corners[i]->projected_pos;
    }
    return SUCCESS;
}
