/*
** EPITECH PROJECT, 2026
** tile_set.c
** File description:
** Set tile from world at given coordinates
*/
#include "main.h"
#include "world/tile.h"
#include "world/world.h"

int tile_set(world_t *world, int x, int y, tile_t *new_tile)
{
    if (x < 0 || x >= world->size_x || y < 0 || y >= world->size_y)
        return ERROR;
    world->tiles[tile_pos(world, x, y)] = new_tile;
    return SUCCESS;
}
