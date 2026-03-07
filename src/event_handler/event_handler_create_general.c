/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** event_handler_create_general
*/

#include <SFML/Window/Event.h>
#include <stdlib.h>
#include "event_handler/event_handler.h"
#include "main.h"

int event_handler_create_general(sfEventType event_type,
    int (*handle_general)(game_t *game, sfEvent *event))
{
    event_handler_t *handler = malloc(sizeof(event_handler_t));
    if (!handler)
        return ERROR;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = event_type;
    handler->handle_general = handle_general;
    handler->element = NULL;
    handler->skeleton = NULL;
    handler->handle_element = NULL;
    return SUCCESS;
}
