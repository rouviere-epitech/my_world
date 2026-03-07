/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** game_add_general_event_handler
*/

#include "array.h"
#include "event_handler/event_handler.h"
#include "game/game.h"
#include "main.h"

int game_add_general_event_handler(game_t *game,
    sfEventType event_type,
    int (*handle_general)(game_t *game, sfEvent *event))
{
    event_handler_t *handler =
        event_handler_create_general(event_type, handle_general);
    if (!handler)
        return ERROR;
    if (array_push(game->event_handlers, handler) == ERROR) {
        event_handler_destroy(handler);
        return ERROR;
    }
    return SUCCESS;
}
