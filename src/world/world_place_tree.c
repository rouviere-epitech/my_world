/*
** EPITECH PROJECT, 2026
** world_place_tree.c
** File description:
** Function to place a tree in the world
*/
#include "game/game.h"
#include "main.h"
#include "registry/registry.h"
#include "vector3i.h"
#include "world/contracts.h"
#include "world/world.h"

static void world_place_relative_block(world_t *world,
    item_t *item,
    vector3i_t *base,
    vector3i_t *offset)
{
    vector3i_t target_pos;

    target_pos.x = base->x + offset->x;
    target_pos.y = base->y + offset->y;
    target_pos.z = base->z + offset->z;
    world_place_block(world, item, &target_pos);
}

static void
place_tree_leaf_layer1_1(world_t *world, item_t *item, vector3i_t *base)
{
    vector3i_t offset = {0, 1, 2};

    world_place_relative_block(world, item, base, &offset);
    offset = (vector3i_t){0, -1, 2};
    world_place_relative_block(world, item, base, &offset);
    offset = (vector3i_t){1, 0, 2};
    world_place_relative_block(world, item, base, &offset);
    offset = (vector3i_t){-1, 0, 2};
    world_place_relative_block(world, item, base, &offset);
    offset = (vector3i_t){-1, -1, 2};
    world_place_relative_block(world, item, base, &offset);
    offset = (vector3i_t){1, -1, 2};
    world_place_relative_block(world, item, base, &offset);
    offset = (vector3i_t){-1, 1, 2};
    world_place_relative_block(world, item, base, &offset);
    offset = (vector3i_t){1, 1, 2};
    world_place_relative_block(world, item, base, &offset);
}

static void
place_tree_leaf_layer1_2(world_t *world, item_t *item, vector3i_t *base)
{
    vector3i_t offset = {2, 0, 2};

    world_place_relative_block(world, item, base, &offset);
    offset = (vector3i_t){-2, 0, 2};
    world_place_relative_block(world, item, base, &offset);
    offset = (vector3i_t){0, 2, 2};
    world_place_relative_block(world, item, base, &offset);
    offset = (vector3i_t){0, -2, 2};
    world_place_relative_block(world, item, base, &offset);
}

static void
place_tree_leaf_layer2(world_t *world, item_t *item, vector3i_t *base)
{
    vector3i_t offset = {0, 1, 0};

    offset = (vector3i_t){0, 0, 3};
    world_place_relative_block(world, item, base, &offset);
    offset = (vector3i_t){1, 0, 3};
    world_place_relative_block(world, item, base, &offset);
    offset = (vector3i_t){-1, 0, 3};
    world_place_relative_block(world, item, base, &offset);
    offset = (vector3i_t){0, 1, 3};
    world_place_relative_block(world, item, base, &offset);
    offset = (vector3i_t){0, -1, 3};
    world_place_relative_block(world, item, base, &offset);
    offset = (vector3i_t){0, 0, 4};
    world_place_relative_block(world, item, base, &offset);
}

static void place_tree_trunk(world_t *world, item_t *item, vector3i_t *base)
{
    vector3i_t offset = {0, 0, 0};

    world_place_relative_block(world, item, base, &offset);
    offset.z++;
    world_place_relative_block(world, item, base, &offset);
    offset.z++;
    world_place_relative_block(world, item, base, &offset);
    offset.z++;
    world_place_relative_block(world, item, base, &offset);
}

int world_place_tree(game_t *game, vector3i_t *pos)
{
    world_t *world = &game->world;
    item_t *wood = registry_get_item(game->registry, "wood");
    item_t *leaf = registry_get_item(game->registry, "leaf");

    place_tree_trunk(world, wood, pos);
    place_tree_leaf_layer1_1(world, leaf, pos);
    place_tree_leaf_layer1_2(world, leaf, pos);
    place_tree_leaf_layer2(world, leaf, pos);
    return SUCCESS;
}
