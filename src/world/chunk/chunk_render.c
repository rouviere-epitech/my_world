/*
** EPITECH PROJECT, 2026
** chunk_render.c
** File description:
** Chunk rendering function
*/
#include <SFML/Graphics.h>
#include <stdlib.h>
#include "game/game.h"
#include "utils.h"
#include "world/block.h"
#include "world/chunk.h"

void chunk_render(game_t *game, chunk_t *chunk)
{
    block_t **blocks = NULL;

    if (chunk->camera_depth > CHUNK_SIZE * 2)
        return;
    blocks = malloc(sizeof(block_t *) * chunk->blocks->count);
    for (int i = 0; i < chunk->blocks->count; i++) {
        blocks[i] = chunk->blocks->data[i];
    }
    blocks_quicksort(blocks, 0, chunk->blocks->count - 1);
    for (int i = 0; i < chunk->blocks->count; i++) {
        block_render(game, blocks[i]);
    }
    free(blocks);
}
