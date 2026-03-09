/*
** EPITECH PROJECT, 2026
** ui_move_toolbar.c
** File description:
** Function to move the toolbar with the mouse wheel
*/
#include "game/game.h"
#include "main.h"
#include "ui/toolbar.h"

static int ui_toolbar_handle_move(game_t *game, sfEvent *event)
{
    if (event->mouseWheelScroll.wheel != sfMouseVerticalWheel)
        return SUCCESS;
    if (event->mouseWheelScroll.delta < 0)
        game->ui.toolbar.selected = (game->ui.toolbar.selected + 1) % 9;
    if (event->mouseWheelScroll.delta > 0)
        game->ui.toolbar.selected = (game->ui.toolbar.selected - 1 + 9) % 9;
    return SUCCESS;
}

void ui_toolbar_register_move(game_t *game)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = sfEvtMouseWheelScrolled;
    handler->handle_general = ui_toolbar_handle_move;
    game_add_event_handler(game, handler);
}
