/*
** EPITECH PROJECT, 2026
** tile_toggle_select.c
** File description:
** Function to toggle the selected state of a tile
*/
#include <SFML/Window/Event.h>
#include <unistd.h>
#include "event_handler/event_handler.h"
#include "game/game.h"
#include "main.h"
#include "world/tile.h"

static int tile_toggle_select(game_t *game, sfEvent *event, void *object)
{
    tile_t *tile = (tile_t *)object;

    (void)game;
    (void)event;
    tile->selected = !tile->selected;
    write(1, "Tile selection toggled\n", 24);
    return SUCCESS;
}

void tile_register_toggle_select(game_t *game, tile_t *tile)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_ELEMENT;
    handler->event_type = sfEvtMouseButtonPressed;
    handler->handle_element = (handle_element_t)tile_toggle_select;
    handler->element = tile;
    handler->skeleton = tile->skeleton;
    game_add_event_handler(game, handler);
}
