/*
** EPITECH PROJECT, 2026
** chunk_create.c
** File description:
** Chunk creation and initialization functions
*/

#include <stdlib.h>
#include "array.h"
#include "world/block.h"
#include "world/chunk.h"
#include "world/contracts.h"

chunk_t *chunk_create(sfVector2i *pos)
{
    chunk_t *chunk = malloc(sizeof(chunk_t));

    if (!chunk)
        return NULL;
    chunk->pos = *pos;
    chunk->blocks = array_create((array_element_destroy_t)block_destroy);
    chunk->camera_depth = 0.0f;
    if (!chunk->blocks) {
        free(chunk);
        return NULL;
    }
    return chunk;
}
