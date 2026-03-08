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

static int create_base_blocks(chunk_t *chunk)
{
    for (int i = 0; i < CHUNK_SIZE; i++) {
        for (int j = 0; j < CHUNK_SIZE; j++) {
            vector3i_t block_pos = {chunk->pos.x + i, chunk->pos.y + j, 0};
            block_t *block = block_create(block_pos);
            if (!block)
                return ERROR;
            array_push(chunk->blocks, block);
        }
    }
    return SUCCESS;
}

chunk_t *chunk_create(sfVector2i pos)
{
    chunk_t *chunk = malloc(sizeof(chunk_t));

    if (!chunk)
        return NULL;
    chunk->pos = pos;
    chunk->blocks = array_create((array_element_destroy_t)block_destroy);
    if (!chunk->blocks || create_base_blocks(chunk) == ERROR) {
        free(chunk);
        return NULL;
    }
    return chunk;
}
