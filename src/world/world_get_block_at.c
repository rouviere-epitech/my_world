/*
** EPITECH PROJECT, 2026
** world_get_block_at.c
** File description:
** Function to get a block at a specific world position
*/
#include "world/block.h"
#include "world/chunk.h"
#include "world/contracts.h"
#include "world/world.h"

block_t *world_get_block_at(world_t *world, vector3i_t *pos)
{
    chunk_t *chunk = world_get_chunk_at(world, pos);
    block_t *block = NULL;

    if (!chunk)
        return NULL;
    for (int i = 0; i < chunk->blocks->count; i++) {
        block = chunk->blocks->data[i];
        if (block->pos.x == pos->x && block->pos.y == pos->y &&
            block->pos.z == pos->z)
            return block;
    }
    return NULL;
}
