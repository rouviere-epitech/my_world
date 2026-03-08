/*
** EPITECH PROJECT, 2026
** camera_move_front.c
** File description:
** Function to move the camera front
*/
#include <math.h>
#include "camera/camera.h"
#include "game/game.h"
#include "main.h"
#include "renderer/renderer.h"

static int camera_move_front(game_t *game, sfEvent *event)
{
    camera_t *camera = game->renderer.camera;

    (void)event;
    camera->pos.x -= sinf(camera->angle.y) * camera->speed;
    camera->pos.y += cosf(camera->angle.y) * camera->speed;
    camera->updated_this_frame = true;
    return SUCCESS;
}

void camera_register_move_front(game_t *game)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = sfEvtKeyPressed;
    handler->key_code = sfKeyZ;
    handler->handle_general = camera_move_front;
    game_add_event_handler(game, handler);
}
