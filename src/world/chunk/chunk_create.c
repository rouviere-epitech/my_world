/*
** EPITECH PROJECT, 2026
** chunk_create.c
** File description:
** Chunk creation and initialization functions
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "array.h"
#include "world/block.h"
#include "world/chunk.h"
#include "world/contracts.h"

static char *build_chunk_path(char *map_path, sfVector2i *pos)
{
    char *path = NULL;
    char buffer[64];

    snprintf(buffer,
        sizeof(buffer),
        "%s/chunk_%d_%d.chunk",
        map_path,
        pos->x,
        pos->y);
    path = malloc(sizeof(char) * (strlen(buffer) + 1));
    if (!path)
        return NULL;
    strcpy(path, buffer);
    return path;
}

chunk_t *chunk_create(char *map_path, sfVector2i *pos)
{
    chunk_t *chunk = malloc(sizeof(chunk_t));

    if (!chunk)
        return NULL;
    chunk->path = build_chunk_path(map_path, pos);
    if (!chunk->path) {
        free(chunk);
        return NULL;
    }
    chunk->pos = *pos;
    chunk->blocks = array_create((array_element_destroy_t)block_destroy);
    chunk->camera_depth = 0.0f;
    if (!chunk->blocks) {
        free(chunk);
        return NULL;
    }
    return chunk;
}
