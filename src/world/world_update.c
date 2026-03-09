/*
** EPITECH PROJECT, 2026
** world_update.c
** File description:
** Update the world state
*/
#include "game/game.h"
#include "world/chunk.h"
#include "world/world.h"

void world_update(game_t *game, world_t *world)
{
    for (int i = 0; i < world->chunks->count; i++) {
        chunk_update(game, world->chunks->data[i]);
    }
    world->target_block = world_get_camera_block(game);
}
