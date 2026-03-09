/*
** EPITECH PROJECT, 2026
** chunk_render.c
** File description:
** Chunk rendering function
*/
#include <SFML/Graphics.h>
#include "game/game.h"
#include "utils.h"
#include "world/block.h"
#include "world/chunk.h"

void chunk_render(game_t *game, chunk_t *chunk)
{
    if (chunk->camera_depth > CHUNK_SIZE * 2)
        return;
    blocks_quicksort((block_t **)chunk->blocks->data,
        0,
        chunk->blocks->count - 1);
    for (int i = 0; i < chunk->blocks->count; i++) {
        block_render(game, chunk->blocks->data[i]);
    }
}
