/*
** EPITECH PROJECT, 2026
** world_add_block.c
** File description:
** Function to place a block in the world at position
*/
#include "main.h"
#include "world/block.h"
#include "world/chunk.h"
#include "world/world.h"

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
    chunk = world_get_chunk_at(world, pos);
    if (!chunk)
        return SUCCESS;
    return add_block_to_chunk(world, chunk, pos, item);
}
