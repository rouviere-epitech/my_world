/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** game_window_close
*/

#include "game/game.h"
#include "main.h"

static int game_window_close(game_t *game, sfEvent *event)
{
    (void)event;
    sfRenderWindow_close(game->renderer.window);
    return SUCCESS;
}

static void
game_register_key(game_t *game, sfEventType event_type, sfKeyCode key_code)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = event_type;
    handler->key_code = key_code;
    handler->handle_general = game_window_close;
    game_add_event_handler(game, handler);
}

void game_register_window_close(game_t *game)
{
    game_register_key(game, sfEvtClosed, sfKeyUnknown);
    game_register_key(game, sfEvtKeyPressed, sfKeyEscape);
}
