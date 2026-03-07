/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** event_handler_create_sprite
*/

#include "event_handler/event_handler.h"
#include "main.h"
#include <stdlib.h>

int event_handler_create_sprite(void)
{
    event_handler_t *handler = malloc(sizeof(event_handler_t));
    if (!handler)
        return ERROR;
    handler->type = EVENT_HANDLER_TYPE_SPRITE;
    handler->event_type = sfEvtClosed;
    handler->handle_general = NULL;
    handler->sprite = NULL;
    handler->handle_sprite = NULL;
    return SUCCESS;
}
