/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** event_handler_on_event
*/
#include <SFML/Graphics.h>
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

static int point_in_polygon(float px, float py, sfVertexArray *skeleton)
{
    size_t count = sfVertexArray_getVertexCount(skeleton);
    int inside = 0;
    size_t j = count - 1;
    const sfVector2f *vi;
    const sfVector2f *vj;

    for (size_t i = 0; i < count; i++) {
        vi = &sfVertexArray_getVertex(skeleton, i)->position;
        vj = &sfVertexArray_getVertex(skeleton, j)->position;
        if (((vi->y > py) != (vj->y > py)) &&
            (px < (vj->x - vi->x) * (py - vi->y) / (vj->y - vi->y) + vi->x))
            inside = !inside;
        j = i;
    }
    return inside;
}

static int event_in_skeleton(sfEvent *event, sfVertexArray *skeleton)
{
    if (!skeleton || !is_positional_event(event->type))
        return 0;
    return point_in_polygon((float)event->mouseButton.x,
        (float)event->mouseButton.y,
        skeleton);
}

int event_handler_on_event(game_t *game,
    event_handler_t *handler,
    sfEvent *event)
{
    if (event->type != handler->event_type)
        return SUCCESS;
    if (is_key_event(event->type) && !event_key_matches(handler, event))
        return SUCCESS;
    if (handler->type == EVENT_HANDLER_TYPE_GENERAL)
        return handler->handle_general(game, event);
    if (handler->type == EVENT_HANDLER_TYPE_ELEMENT &&
        event_in_skeleton(event, handler->skeleton))
        return handler->handle_element(game, event, handler->element);
    return SUCCESS;
}
