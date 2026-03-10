/*
** EPITECH PROJECT, 2026
** world_render.c
** File description:
** Render the world
*/
#include "game/game.h"
#include "utils.h"
#include "world/chunk.h"
#include "world/world.h"

void world_render(game_t *game, world_t *world)
{
    chunks_quicksort(world->surrounding_chunks, 0, 8);
    for (int i = 0; i < 9; i++) {
        chunk_render(game, world->surrounding_chunks[i]);
    }
}
