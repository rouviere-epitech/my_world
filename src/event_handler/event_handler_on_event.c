/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** event_handler_on_event
*/

#include "event_handler/event_handler.h"
#include "main.h"

int event_handler_on_event(game_t *game, event_handler_t *handler,
    sfEvent event)
{
    if (handler->type == EVENT_HANDLER_TYPE_GENERAL)
        return handler->handle_general(game, &event);
    if (handler->type == EVENT_HANDLER_TYPE_SPRITE)
        return handler->handle_sprite(game, &event, handler->sprite);
    return SUCCESS;
}
