/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** event_handler_destroy
*/
#include <stdlib.h>
#include "event_handler/event_handler.h"

void event_handler_destroy(event_handler_t *event_handler)
{
    free(event_handler);
}
