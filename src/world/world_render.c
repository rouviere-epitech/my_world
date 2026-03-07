/*
** EPITECH PROJECT, 2026
** world_render.c
** File description:
** Render the world, including the grid and tiles
*/
#include "game/game.h"
#include "world/tile.h"
#include "world/world.h"

void world_render(game_t *game, world_t *world)
{
    for (int y = 0; y < world->size_y; y++) {
        for (int x = 0; x < world->size_x; x++) {
            tile_render(game, world->tiles[tile_pos(world, x, y)]);
        }
    }
}
