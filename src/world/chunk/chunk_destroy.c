/*
** EPITECH PROJECT, 2026
** chunk_destroy.c
** File description:
** Chunk destruction functions
*/
#include <stdlib.h>
#include "array.h"
#include "world/chunk.h"
#include "world/contracts.h"

void chunk_destroy(chunk_t *chunk)
{
    if (!chunk)
        return;
    chunk_save(chunk);
    array_destroy(chunk->blocks, 1);
    free(chunk->path);
    free(chunk);
}
