/*
** EPITECH PROJECT, 2026
** world_init.c
** File description:
** Function to init a world
*/
#include <stdlib.h>
#include "main.h"
#include "world/grid.h"
#include "world/tile.h"
#include "world/world.h"

static void world_setall_tiles_null(world_t *world)
{
    for (int y = 0; y < world->size_y; y++) {
        for (int x = 0; x < world->size_x; x++) {
            world->tiles[tile_pos(world, x, y)] = NULL;
        }
    }
}

static int world_create_tiles_line(world_t *world, int y)
{
    tile_t *tile = NULL;

    for (int x = 0; x < world->size_x; x++) {
        tile = tile_create(world->grid, x, y);
        if (!tile)
            return ERROR;
        if (tile_set(world, x, y, tile) == ERROR) {
            free(tile);
            return ERROR;
        }
    }
    return SUCCESS;
}

static int world_init_tiles(world_t *world)
{
    world_setall_tiles_null(world);
    for (int y = 0; y < world->size_y; y++) {
        if (world_create_tiles_line(world, y) == ERROR)
            return ERROR;
    }
    return SUCCESS;
}

int world_init(world_t *world, int size)
{
    world->tiles = malloc(sizeof(tile_t *) * (size * size));
    if (!world->tiles) {
        free(world);
        return ERROR;
    }
    world->size_x = size;
    world->size_y = size;
    world->grid = grid_create(world);
    if (!world->grid) {
        world_clean(world);
        return ERROR;
    }
    if (world_init_tiles(world) == ERROR) {
        world_clean(world);
        return ERROR;
    }
    return SUCCESS;
}
