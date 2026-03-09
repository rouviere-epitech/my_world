/*
** EPITECH PROJECT, 2026
** world_get_chunk_at.c
** File description:
** Function to get a chunk at a specific world position
*/
#include <math.h>
#include "vector3i.h"
#include "world/chunk.h"
#include "world/contracts.h"
#include "world/world.h"

chunk_t *world_get_chunk_at(world_t *world, vector3i_t *pos)
{
    int chunk_x = (int)floor((double)pos->x / CHUNK_SIZE) * CHUNK_SIZE;
    int chunk_y = (int)floor((double)pos->y / CHUNK_SIZE) * CHUNK_SIZE;
    chunk_t *chunk = NULL;

    for (int i = 0; i < world->chunks->count; i++) {
        chunk = world->chunks->data[i];
        if (chunk->pos.x == chunk_x && chunk->pos.y == chunk_y)
            return chunk;
    }
    return NULL;
}
