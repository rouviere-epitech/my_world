/*
** EPITECH PROJECT, 2026
** world_clean.c
** File description:
** Function to clean a world and free its resources
*/
#include <stdlib.h>
#include "world/grid.h"
#include "world/tile.h"
#include "world/world.h"

void world_clean(world_t *world)
{
    if (!world)
        return;
    for (int y = 0; y < world->size_y; y++) {
        for (int x = 0; x < world->size_x; x++) {
            tile_destroy(world->tiles[tile_pos(world, x, y)]);
        }
    }
    grid_destroy(world->grid);
    free(world->tiles);
}
