/*
** EPITECH PROJECT, 2026
** chunk_update.c
** File description:
** Chunk update functions, including block updates
*/
#include "game/game.h"
#include "world/block.h"
#include "world/chunk.h"

void chunk_update(game_t *game, chunk_t *chunk)
{
    for (int i = 0; i < chunk->blocks->count; i++) {
        block_update(game, chunk->blocks->data[i]);
    }
    chunk->camera_depth = chunk_calculate_depth(chunk, &game->camera);
}
