/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** event_handler_destroy
*/

#include "event_handler/event_handler.h"
#include "main.h"
#include "stdlib.h"

void event_handler_destroy(event_handler_t *event_handler)
{
    if (event_handler->sprite)
        sfSprite_destroy(event_handler->sprite);
    if (event_handler->handle_sprite)
        event_handler->handle_sprite = NULL;
    if (event_handler->handle_general)
        event_handler->handle_general = NULL;
    free(event_handler);
}
