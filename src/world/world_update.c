/*
** EPITECH PROJECT, 2026
** world_update.c
** File description:
** Update the world state, including grid projections
*/
#include "game/game.h"
#include "world/grid.h"
#include "world/tile.h"
#include "world/world.h"

void world_update(game_t *game, world_t *world)
{
    grid_update(world, world->grid, &game->renderer);
    for (int y = 0; y < world->size_y; y++) {
        for (int x = 0; x < world->size_x; x++) {
            tile_update(world->grid, world->tiles[tile_pos(world, x, y)]);
        }
    }
}
