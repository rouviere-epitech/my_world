/*
** EPITECH PROJECT, 2026
** chunk_generate.c
** File description:
** Function to generate a chunk
*/
#include "array.h"
#include "game/game.h"
#include "main.h"
#include "registry/registry.h"
#include "utils.h"
#include "vector3i.h"
#include "world/block.h"
#include "world/chunk.h"
#include "world/contracts.h"

static int
create_block_at(world_t *world, chunk_t *chunk, item_t *item, vector3i_t *pos)
{
    block_t *block = NULL;

    block = block_create(world, pos, item);
    if (!block)
        return ERROR;
    return array_push(chunk->blocks, block);
}

static int chunk_init_column(game_t *game,
    chunk_t *chunk,
    item_t **layers,
    vector3i_t *pos)
{
    int max_z = get_procedural_height(pos->x, pos->y);

    pos->z = 0;
    if (create_block_at(&game->world, chunk, layers[0], pos) == ERROR)
        return ERROR;
    for (pos->z = 1; pos->z < max_z; pos->z++) {
        if (create_block_at(&game->world, chunk, layers[1], pos) == ERROR)
            return ERROR;
    }
    if (create_block_at(&game->world, chunk, layers[2], pos) == ERROR)
        return ERROR;
    return SUCCESS;
}

static int
chunk_init_line(game_t *game, chunk_t *chunk, item_t **layers, vector3i_t *pos)
{
    int max_y = (chunk->pos.y + 1) * CHUNK_SIZE;

    pos->y = chunk->pos.y * CHUNK_SIZE;
    for (; pos->y < max_y; pos->y++) {
        if (chunk_init_column(game, chunk, layers, pos) == ERROR)
            return ERROR;
    }
    return SUCCESS;
}

static void chunk_place_trees(game_t *game, chunk_t *chunk)
{
    sfVector2i tree1 = {0, 0};
    sfVector2i tree2 = {0, 0};
    sfVector2i tree3 = {0, 0};
    sfVector2i *tree_positions[3] = {&tree1, &tree2, &tree3};
    int tree_count = generate_chunk_trees(&chunk->pos, tree_positions);
    vector3i_t tree_pos = {0, 0, 0};
    int z = 0;

    for (int i = 0; i < tree_count; i++) {
        z = get_procedural_height(tree_positions[i]->x, tree_positions[i]->y);
        tree_pos.x = tree_positions[i]->x;
        tree_pos.y = tree_positions[i]->y;
        tree_pos.z = z + 1;
        world_place_tree(game, &tree_pos);
    }
}

int chunk_generate(game_t *game, chunk_t *chunk)
{
    vector3i_t pos = {0, 0, 0};
    item_t *layers[3] = {NULL, NULL, NULL};
    int max_x = (chunk->pos.x + 1) * CHUNK_SIZE;

    layers[0] = registry_get_item(game->registry, "bedrock");
    layers[1] = registry_get_item(game->registry, "stone");
    layers[2] = registry_get_item(game->registry, "grass");
    pos.x = chunk->pos.x * CHUNK_SIZE;
    if (!layers[0] || !layers[1] || !layers[2])
        return ERROR;
    for (; pos.x < max_x; pos.x++) {
        if (chunk_init_line(game, chunk, layers, &pos) == ERROR)
            return ERROR;
    }
    chunk_place_trees(game, chunk);
    return SUCCESS;
}
