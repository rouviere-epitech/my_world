/*
** EPITECH PROJECT, 2026
** renderer_camera_move_down.c
** File description:
** Function to move the camera down
*/
#include <SFML/Window/Keyboard.h>
#include "event_handler/event_handler.h"
#include "game/game.h"
#include "main.h"
#include "renderer/renderer.h"

static int camera_move_down(game_t *game, sfEvent *event)
{
    (void)event;
    game->renderer.camera->pos.z -= game->renderer.camera->speed;
    game->renderer.camera->updated_this_frame = true;
    return SUCCESS;
}

void camera_register_move_down(game_t *game)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = sfEvtKeyPressed;
    handler->key_code = sfKeyLControl;
    handler->handle_general = camera_move_down;
    game_add_event_handler(game, handler);
}
