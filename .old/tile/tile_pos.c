/*
** EPITECH PROJECT, 2026
** tile_pos.c
** File description:
** Get tile position in world array
*/
#include "world/tile.h"
#include "world/world.h"

int tile_pos(world_t *world, int x, int y)
{
    return y * world->size_x + x;
}
