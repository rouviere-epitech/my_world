/*
** EPITECH PROJECT, 2026
** camera_reset_view.c
** File description:
** Function to reset the camera view to default
*/
#include <unistd.h>
#include "game/game.h"
#include "main.h"

static int camera_reset_view(game_t *game, sfEvent *event)
{
    (void)event;
    camera_default_view(game, &game->camera);
    write(1, "Camera reset\n", 13);
    return SUCCESS;
}

void camera_register_reset_view(game_t *game)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = sfEvtKeyPressed;
    handler->key_code = sfKeyR;
    handler->handle_general = camera_reset_view;
    game_add_event_handler(game, handler);
}
