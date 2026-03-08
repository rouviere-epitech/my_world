/*
** EPITECH PROJECT, 2026
** tile_get.c
** File description:
** Get tile from world at given coordinates
*/
#include "main.h"
#include "world/tile.h"
#include "world/world.h"

tile_t *tile_get(world_t *world, int x, int y)
{
    if (x < 0 || x >= world->size_x || y < 0 || y >= world->size_y) {
        return NULL;
    }
    return world->tiles[tile_pos(world, x, y)];
}
