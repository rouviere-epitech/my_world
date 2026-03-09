/*
** EPITECH PROJECT, 2026
** chunk_init_platform.c
** File description:
** Function to initialize a chunk with a flat platform of blocks
*/
#include "array.h"
#include "game/game.h"
#include "main.h"
#include "registry/registry.h"
#include "world/block.h"
#include "world/chunk.h"
#include "world/contracts.h"

static int create_base_block_line(world_t *world,
    chunk_t *chunk,
    item_t *block_item,
    int x)
{
    vector3i_t block_pos = {0, 0, 0};
    block_t *block = NULL;

    for (int y = 0; y < CHUNK_SIZE; y++) {
        block_pos.x = chunk->pos.x + x;
        block_pos.y = chunk->pos.y + y;
        block = block_create(world, &block_pos, block_item);
        if (!block)
            return ERROR;
        array_push(chunk->blocks, block);
    }
    return SUCCESS;
}

int chunk_init_platform(game_t *game, chunk_t *chunk)
{
    item_t *block_item = registry_get_item(game->registry, "grass");

    if (!block_item)
        return ERROR;
    for (int x = 0; x < CHUNK_SIZE; x++) {
        if (create_base_block_line(&game->world, chunk, block_item, x) == ERROR)
            return ERROR;
    }
    return SUCCESS;
}
