/*
** EPITECH PROJECT, 2026
** world_place_block.c
** File description:
** Function to place a block in the world when the player clicks
*/
#include <SFML/Window/Event.h>
#include <math.h>
#include "game/game.h"
#include "main.h"
#include "vector3i.h"
#include "world/block.h"
#include "world/chunk.h"
#include "world/contracts.h"
#include "world/world.h"
#include "string.h"

static chunk_t *create_chunk_for_block(game_t *game, vector3i_t *pos)
{
    world_t *world = &game->world;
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

static int world_destroy_block(game_t *game)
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

static chunk_t *get_or_create_chunk(game_t *game, vector3i_t *pos)
{
    chunk_t *chunk = world_get_chunk_at(&game->world, pos);

    if (!chunk)
        chunk = create_chunk_for_block(game, pos);
    return chunk;
}

static int add_block_to_chunk(world_t *world, chunk_t *chunk,
    vector3i_t *pos, item_t *item)
{
    block_t *block = block_create(world, pos, item);

    if (!block || array_push(chunk->blocks, block) == ERROR) {
        block_destroy(block);
        return SUCCESS;
    }
    return SUCCESS;
}

static int world_place_block(game_t *game)
{
    world_t *world = &game->world;
    vector3i_t target_pos = {0, 0, 0};
    int slot_index = game->ui.toolbar.selected;
    item_t *item = game->ui.toolbar.slots[slot_index];
    chunk_t *chunk = NULL;

    if (!world->target_block || !item || !item->is_block)
        return SUCCESS;
    block_get_neighbor_pos(world->target_block, world->target_face->type,
        &target_pos);
    chunk = get_or_create_chunk(game, &target_pos);
    if (!chunk)
        return SUCCESS;
    return add_block_to_chunk(world, chunk, &target_pos, item);
}

static int world_interact_block(game_t *game, sfEvent *event)
{
    if (event->mouseButton.button == sfMouseLeft)
        return world_destroy_block(game);
    else if (event->mouseButton.button == sfMouseRight)
        return world_place_block(game);
    return SUCCESS;
}

void world_register_interact_block(game_t *game)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = sfEvtMouseButtonPressed;
    handler->handle_general = world_interact_block;
    game_add_event_handler(game, handler);
}
