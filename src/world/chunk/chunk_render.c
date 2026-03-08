/*
** EPITECH PROJECT, 2026
** chunk_render.c
** File description:
** Chunk rendering function
*/
#include "game/game.h"
#include "world/block.h"
#include "world/chunk.h"

void chunk_render(game_t *game, chunk_t *chunk)
{
    for (int i = 0; i < chunk->blocks->count; i++) {
        block_render(game, chunk->blocks->data[i]);
    }
}
