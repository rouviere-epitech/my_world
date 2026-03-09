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
    vector3i_t world_pos;

    for (int y = 0; y < CHUNK_SIZE; y++) {
        world_pos.x = chunk->pos.x * CHUNK_SIZE + block_pos->x;
        world_pos.y = chunk->pos.y * CHUNK_SIZE + y;
        world_pos.z = block_pos->z;

        block = block_create(world, &world_pos, block_item);
        if (!block)
            return ERROR;

        array_push(chunk->blocks, block);
    }
    return SUCCESS;
}

static int create_stone_layers(game_t *game, chunk_t *chunk,
    item_t *stone, int x)
{
    vector3i_t pos;

    for (int z = 1; z <= 3; z++) {
        pos = (vector3i_t){x, 0, z};
        if (create_base_block_line(&game->world, chunk, stone, &pos))
            return ERROR;
    }
    return SUCCESS;
}

int chunk_init_platform(game_t *game, chunk_t *chunk)
{
    vector3i_t pos;
    item_t *stone = registry_get_item(game->registry, "stone");
    item_t *grass = registry_get_item(game->registry, "grass");
    item_t *bedrock = registry_get_item(game->registry, "bedrock");

    if (!stone || !grass || !bedrock)
        return ERROR;

    for (int x = 0; x < CHUNK_SIZE; x++) {
        if (create_stone_layers(game, chunk, stone, x))
            return ERROR;

        pos = (vector3i_t){x, 0, 4};
        if (create_base_block_line(&game->world, chunk, grass, &pos))
            return ERROR;

        pos = (vector3i_t){x, 0, 0};
        if (create_base_block_line(&game->world, chunk, bedrock, &pos))
            return ERROR;
    }
    return SUCCESS;
}