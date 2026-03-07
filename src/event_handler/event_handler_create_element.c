/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** event_handler_create_element
*/

#include <SFML/Window/Event.h>
#include <SFML/Window/Keyboard.h>
#include <stdlib.h>
#include "event_handler/event_handler.h"

event_handler_t *event_handler_create()
{
    event_handler_t *handler = malloc(sizeof(event_handler_t));

    if (!handler)
        return NULL;
    handler->type = 0;
    handler->event_type = 0;
    handler->key_code = sfKeyUnknown;
    handler->handle_general = NULL;
    handler->handle_element = NULL;
    handler->element = NULL;
    handler->skeleton = NULL;
    return handler;
}
