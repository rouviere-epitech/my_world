/*
** EPITECH PROJECT, 2026
** tile_destroy.c
** File description:
** Function to destroy a tile
*/
#include <stdlib.h>
#include "world/tile.h"

void tile_destroy(tile_t *tile)
{
    sfVertexArray_destroy(tile->skeleton);
    free(tile);
}
