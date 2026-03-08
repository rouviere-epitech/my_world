/*
** EPITECH PROJECT, 2026
** chunk_create.c
** File description:
** Chunk creation and initialization functions
*/

#include <stdlib.h>
#include "array.h"
#include "main.h"
#include "world/block.h"
#include "world/chunk.h"
#include "world/contracts.h"

static int create_base_block_line(world_t *world, chunk_t *chunk, int x)
{
    vector3i_t block_pos = {0, 0, 0};
    block_t *block = NULL;

    for (int y = 0; y < CHUNK_SIZE; y++) {
        block_pos.x = chunk->pos.x + x;
        block_pos.y = chunk->pos.y + y;
        block = block_create(world, &block_pos);
        if (!block)
            return ERROR;
        array_push(chunk->blocks, block);
    }
    return SUCCESS;
}

chunk_t *chunk_create(world_t *world, sfVector2i *pos)
{
    chunk_t *chunk = malloc(sizeof(chunk_t));

    if (!chunk)
        return NULL;
    chunk->pos = *pos;
    chunk->blocks = array_create((array_element_destroy_t)block_destroy);
    if (!chunk->blocks) {
        free(chunk);
        return NULL;
    }
    for (int x = 0; x < CHUNK_SIZE; x++) {
        if (create_base_block_line(world, chunk, x) == ERROR) {
            chunk_destroy(chunk);
            return NULL;
        }
    }
    return chunk;
}
