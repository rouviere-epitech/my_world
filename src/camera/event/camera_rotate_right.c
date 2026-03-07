/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** camera_rotate_down
*/

#include "renderer/renderer.h"
#include "game/game.h"
#include <unistd.h>

static void camera_rotate_right(game_t *game, sfEvent *event)
{
    (void)event;
    game->renderer.camera->angle.y += 0.1f;
    write(1, "Camera rotated right\n", 21);
}

void camera_register_rotate_right(game_t *game)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = sfEvtKeyPressed;
    handler->key_code = sfKeyL;
    handler->handle_general = (handle_general_t)camera_rotate_right;
    game_add_event_handler(game, handler);
}
