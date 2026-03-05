/*
** EPITECH PROJECT, 2026
** tile_create.c
** File description:
** Function to create a tile
*/
#include <stdlib.h>
#include "world/tile.h"

tile_t *tile_create(int x, int y)
{
    tile_t *tile = malloc(sizeof(tile_t));
    if (!tile)
        return NULL;
    tile->x = x;
    tile->y = y;
    tile->height = 0;
    tile->selected = 0;
    return tile;
}
