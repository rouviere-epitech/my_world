/*
** EPITECH PROJECT, 2026
** world_place_block.c
** File description:
** Function to place a block in the world when the player clicks
*/
#include <SFML/Window/Event.h>
#include "game/game.h"
#include "main.h"
#include "string.h"
#include "vector3i.h"
#include "world/block.h"
#include "world/chunk.h"
#include "world/contracts.h"
#include "world/world.h"

static int world_handle_destroy_block(game_t *game)
{
    world_t *world = &game->world;
    chunk_t *chunk = NULL;
    block_t *block = world->target_block;

    if (!block || strcmp(block->item->name, "bedrock") == 0)
        return SUCCESS;
    chunk = world_get_chunk_at(world, &block->pos);
    if (!chunk)
        return SUCCESS;
    array_remove_element(chunk->blocks, block);
    block_destroy(block);
    return SUCCESS;
}

static int world_handle_place_block(game_t *game)
{
    world_t *world = &game->world;
    vector3i_t target_pos = {0, 0, 0};
    int slot_index = game->ui.toolbar.selected;
    item_t *item = game->ui.toolbar.slots[slot_index];
    bool is_sapling = item && strcmp(item->name, "sapling") == 0;

    if (!world->target_block || !item || (!item->is_block && !is_sapling))
        return SUCCESS;
    block_get_neighbor_pos(world->target_block,
        world->target_face->type,
        &target_pos);
    if (is_sapling)
        return world_place_tree(game, &target_pos);
    else
        return world_place_block(world, item, &target_pos);
}

static int world_handle_interact_block(game_t *game, sfEvent *event)
{
    if (event->mouseButton.button == sfMouseLeft)
        return world_handle_destroy_block(game);
    else if (event->mouseButton.button == sfMouseRight)
        return world_handle_place_block(game);
    return SUCCESS;
}

void world_register_interact_block(game_t *game)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = sfEvtMouseButtonPressed;
    handler->handle_general = world_handle_interact_block;
    game_add_event_handler(game, handler);
}
