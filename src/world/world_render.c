/*
** EPITECH PROJECT, 2026
** world_render.c
** File description:
** Render the world
*/
#include <stdlib.h>
#include "game/game.h"
#include "utils.h"
#include "world/chunk.h"
#include "world/world.h"

void world_render(game_t *game, world_t *world)
{
    chunk_t **chunks = malloc(sizeof(chunk_t *) * world->chunks->count);

    for (int i = 0; i < world->chunks->count; i++) {
        chunks[i] = world->chunks->data[i];
    }
    chunks_quicksort(chunks, 0, world->chunks->count - 1);
    for (int i = 0; i < world->chunks->count; i++) {
        chunk_render(game, chunks[i]);
    }
    free(chunks);
}
