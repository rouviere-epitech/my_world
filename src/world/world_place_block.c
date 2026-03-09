/*
** EPITECH PROJECT, 2026
** world_add_block.c
** File description:
** Function to place a block in the world at position
*/
#include <math.h>
#include "main.h"
#include "world/block.h"
#include "world/chunk.h"
#include "world/world.h"

static chunk_t *create_chunk_for_block(world_t *world, vector3i_t *pos)
{
    chunk_t *chunk = NULL;
    sfVector2i chunk_pos = {0, 0};

    chunk_pos.x = (int)floor((double)pos->x / CHUNK_SIZE) * CHUNK_SIZE;
    chunk_pos.y = (int)floor((double)pos->y / CHUNK_SIZE) * CHUNK_SIZE;
    chunk = chunk_create(&chunk_pos);
    if (!chunk || array_push(world->chunks, chunk) == ERROR) {
        chunk_destroy(chunk);
        return NULL;
    }
    return chunk;
}

static chunk_t *get_or_create_chunk(world_t *world, vector3i_t *pos)
{
    chunk_t *chunk = world_get_chunk_at(world, pos);

    if (!chunk)
        chunk = create_chunk_for_block(world, pos);
    return chunk;
}

static int add_block_to_chunk(world_t *world,
    chunk_t *chunk,
    vector3i_t *pos,
    item_t *item)
{
    block_t *block = block_create(world, pos, item);

    if (!block || array_push(chunk->blocks, block) == ERROR) {
        block_destroy(block);
        return SUCCESS;
    }
    return SUCCESS;
}

int world_place_block(world_t *world, item_t *item, vector3i_t *pos)
{
    chunk_t *chunk = NULL;
    block_t *block = world_get_block_at(world, pos);

    if (block)
        return SUCCESS;
    chunk = get_or_create_chunk(world, pos);
    if (!chunk)
        return SUCCESS;
    return add_block_to_chunk(world, chunk, pos, item);
}
