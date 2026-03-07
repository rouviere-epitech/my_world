/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** event_handler_on_event
*/

#include <SFML/Window/Event.h>
#include "event_handler/event_handler.h"
#include "main.h"

static int is_key_event(sfEventType event_type)
{
    return event_type == sfEvtKeyPressed || event_type == sfEvtKeyReleased;
}

static int event_key_matches(event_handler_t *handler, sfEvent *event)
{
    return handler->key_code == sfKeyUnknown ||
           event->key.code == handler->key_code;
}

static int is_positional_event(sfEventType event_type)
{
    return event_type == sfEvtMouseMoved ||
           event_type == sfEvtMouseButtonPressed ||
           event_type == sfEvtMouseButtonReleased;
}

static int event_in_element(sfEvent *event, void *element)
{
    sfVector2f mouse_pos;
    sfFloatRect bounds;

    if (!element || !is_positional_event(event->type))
        return 0;
    mouse_pos.x = event->mouseMove.x;
    mouse_pos.y = event->mouseMove.y;
    bounds = sfVertexArray_getBounds((sfVertexArray *)element);
    return sfFloatRect_contains(&bounds, mouse_pos.x, mouse_pos.y);
}

int event_handler_on_event(game_t *game,
    event_handler_t *handler,
    sfEvent event)
{
    if (event.type != handler->event_type)
        return SUCCESS;
    if (is_key_event(event.type) && !event_key_matches(handler, &event))
        return SUCCESS;
    if (handler->type == EVENT_HANDLER_TYPE_GENERAL)
        return handler->handle_general(game, &event);
    if (handler->type == EVENT_HANDLER_TYPE_ELEMENT &&
        event_in_element(&event, handler->element))
        return handler->handle_element(game, &event, handler->element);
    return SUCCESS;
}
