/*
** EPITECH PROJECT, 2026
** world_place_block.c
** File description:
** Function to place a block in the world when the player clicks
*/
#include <SFML/Window/Event.h>
#include "game/game.h"
#include "main.h"
#include "vector3i.h"
#include "world/block.h"
#include "world/chunk.h"
#include "world/contracts.h"
#include "world/world.h"

static int world_place_block(game_t *game, sfEvent *event)
{
    world_t *world = &game->world;
    chunk_t *chunk = NULL;
    vector3i_t target_pos = {0, 0, 0};
    int slot_index = game->toolbar.selected;
    item_t *item = game->toolbar.slots[slot_index];
    block_t *block;

    (void)event;
    if (!world->target_block || !item || !item->is_block)
        return SUCCESS;
    target_pos =
        block_get_neighbor_pos(world->target_block, world->target_face->type);
    chunk = world_get_chunk_at(world, &target_pos);
    if (!chunk)
        return SUCCESS;
    block = block_create(world, &target_pos, item);
    if (!block || array_push(chunk->blocks, block) == ERROR) {
        block_destroy(block);
        return SUCCESS;
    }
    return SUCCESS;
}

void world_register_place_block(game_t *game)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = sfEvtMouseButtonPressed;
    handler->handle_general = world_place_block;
    game_add_event_handler(game, handler);
}
