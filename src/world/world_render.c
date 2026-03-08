/*
** EPITECH PROJECT, 2026
** world_render.c
** File description:
** Render the world
*/
#include "game/game.h"
#include "world/chunk.h"
#include "world/world.h"

void world_render(game_t *game, world_t *world)
{
    for (int i = 0; i < world->chunks->count; i++) {
        chunk_render(game, world->chunks->data[i]);
    }
}
