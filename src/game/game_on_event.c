/*
** EPITECH PROJECT, 2026
** game_on_event.c
** File description:
** Function to handle an event using game's event_handlers
*/
#include "array.h"
#include "event_handler/event_handler.h"
#include "game/game.h"
#include "main.h"

int game_on_event(game_t *game, sfEvent *event)
{
    event_handler_t *handler;

    for (int i = 0; i < game->event_handlers->count; i++) {
        handler = (event_handler_t *)game->event_handlers->data[i];
        if (event_handler_on_event(game, handler, event) == ERROR)
            return ERROR;
    }
    return SUCCESS;
}
