/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** renderer_camera_move_down
*/
#include <unistd.h>
#include "event_handler/event_handler.h"
#include "game/game.h"
#include "renderer/renderer.h"

static void camera_handle_move_down(game_t *game, sfEvent *event)
{
    (void)event;
    game->renderer.camera->pos.y -= 10;
    write(1, "Camera moved down\n", 18);
}

void camera_register_move_down(game_t *game)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = sfEvtKeyPressed;
    handler->key_code = sfKeyDown;
    handler->handle_general = (handle_general_t)camera_handle_move_down;
    game_add_event_handler(game, handler);
}
