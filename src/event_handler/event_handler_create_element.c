/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** event_handler_create_element
*/

#include <SFML/Window/Event.h>
#include <stdlib.h>
#include "event_handler/event_handler.h"
#include "main.h"

int event_handler_create_element(sfEventType event_type,
    int (*handle_element)(game_t *game, sfEvent *event, void *element),
    void *element,
    sfVertexArray *skeleton)
{
    event_handler_t *handler = malloc(sizeof(event_handler_t));
    if (!handler)
        return ERROR;
    handler->type = EVENT_HANDLER_TYPE_ELEMENT;
    handler->event_type = event_type;
    handler->handle_general = NULL;
    handler->handle_element = handle_element;
    handler->element = element;
    handler->skeleton = skeleton;
    return SUCCESS;
}
