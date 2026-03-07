/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** camera_rotate_up
*/

#include "renderer/renderer.h"
#include <unistd.h>
#include "game/game.h"

static void camera_rotate_up(game_t *game, sfEvent *event)
{
    (void)event;
    game->renderer.camera->angle.x += 0.1f;
    write(1, "Camera rotated up\n", 19);
}

void camera_register_rotate_up(game_t *game)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = sfEvtKeyPressed;
    handler->key_code = sfKeyI;
    handler->handle_general = (handle_general_t)camera_rotate_up;
    game_add_event_handler(game, handler);
}
