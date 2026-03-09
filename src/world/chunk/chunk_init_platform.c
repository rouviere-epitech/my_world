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
    vector3i_t *block_pos)
{
    block_t *block = NULL;

    for (int y = 0; y < CHUNK_SIZE; y++) {
        block_pos->x = chunk->pos.x + block_pos->x;
        block_pos->y = chunk->pos.y + y;
        block = block_create(world, block_pos, block_item);
        if (!block)
            return ERROR;
        array_push(chunk->blocks, block);
    }
    return SUCCESS;
}

static int create_pattern_other(vector3i_t *block_pos, game_t *game,
    chunk_t *chunk, int x)
{
    item_t *grass = registry_get_item(game->registry, "grass");
    item_t *bedrock = registry_get_item(game->registry, "bedrock");

    if (!grass || !bedrock)
        return ERROR;
    *block_pos = (vector3i_t){x, 0, 4};
    if (create_base_block_line(&game->world, chunk, grass, block_pos))
        return ERROR;
    *block_pos = (vector3i_t){x, 0, 0};
    if (create_base_block_line(&game->world, chunk, bedrock, block_pos))
        return ERROR;
    return SUCCESS;
}

static int create_pattern_stone(vector3i_t *block_pos, game_t *game,
    chunk_t *chunk, int x)
{
    item_t *stone = registry_get_item(game->registry, "stone");

    if (!stone)
        return ERROR;
    *block_pos = (vector3i_t){x, 0, 3};
    if (create_base_block_line(&game->world, chunk, stone, block_pos))
        return ERROR;
    *block_pos = (vector3i_t){x, 0, 2};
    if (create_base_block_line(&game->world, chunk, stone, block_pos))
        return ERROR;
    *block_pos = (vector3i_t){x, 0, 1};
    if (create_base_block_line(&game->world, chunk, stone, block_pos))
        return ERROR;
    return SUCCESS;
}

int chunk_init_platform(game_t *game, chunk_t *chunk)
{
    vector3i_t block_pos = {0, 0, 0};

    for (int x = 0; x < CHUNK_SIZE; x++) {
        if (create_pattern_stone(&block_pos, game, chunk, x))
            return ERROR;
        if (create_pattern_other(&block_pos, game, chunk, x))
            return ERROR;
    }
    return SUCCESS;
}
