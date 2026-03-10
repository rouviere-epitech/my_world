/*
** EPITECH PROJECT, 2026
** chunk_save.c
** File description:
** Function to save a chunk
*/
#include <stdio.h>
#include <string.h>
#include "main.h"
#include "world/block.h"
#include "world/chunk.h"

static int write_block_to_buffer(FILE *file,
    block_t *block,
    char *buffer,
    size_t *buffer_pos)
{
    int written = snprintf(buffer + *buffer_pos,
        BUFFER_LEN - *buffer_pos,
        "%d,%d,%d,%s\n",
        block->pos.x,
        block->pos.y,
        block->pos.z,
        block->item->name);

    if (written < 0)
        return ERROR;
    *buffer_pos += written;
    if (*buffer_pos >= BUFFER_LEN - 256) {
        if (fwrite(buffer, 1, *buffer_pos, file) != *buffer_pos)
            return ERROR;
        *buffer_pos = 0;
    }
    return SUCCESS;
}

int chunk_save(chunk_t *chunk)
{
    FILE *file = fopen(chunk->path, "w");
    block_t *block = NULL;
    char buffer[BUFFER_LEN];
    size_t buffer_pos = 0;

    if (!file)
        return ERROR;
    setvbuf(file, NULL, _IOFBF, BUFFER_LEN);
    for (int i = 0; i < chunk->blocks->count; i++) {
        block = chunk->blocks->data[i];
        if (write_block_to_buffer(file, block, buffer, &buffer_pos) == ERROR) {
            fclose(file);
            return ERROR;
        }
    }
    if (buffer_pos > 0) {
        if (fwrite(buffer, 1, buffer_pos, file) != buffer_pos) {
            fclose(file);
            return ERROR;
        }
    }
    fclose(file);
    return SUCCESS;
}
