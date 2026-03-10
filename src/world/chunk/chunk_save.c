/*
** EPITECH PROJECT, 2026
** chunk_save.c
** File description:
** Function to save a chunk
*/
#include <stdio.h>
#include "main.h"
#include "world/block.h"
#include "world/chunk.h"

int chunk_save(chunk_t *chunk)
{
    FILE *file = fopen(chunk->path, "w");
    block_t *block = NULL;

    if (!file)
        return ERROR;
    for (int i = 0; i < chunk->blocks->count; i++) {
        block = chunk->blocks->data[i];
        fprintf(file,
            "%d,%d,%d,%s\n",
            block->pos.x,
            block->pos.y,
            block->pos.z,
            block->item->name);
    }
    fclose(file);
    return SUCCESS;
}
