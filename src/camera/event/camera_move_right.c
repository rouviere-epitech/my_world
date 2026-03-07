/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** camera_move_right
*/

#include "renderer/renderer.h"
#include <unistd.h>
#include "game/game.h"

static void camera_move_right(game_t *game, sfEvent *event)
{
    (void)event;
    game->renderer.camera->pos.x -= 10;
    write(1, "Camera moved right\n", 19);
}

void camera_register_move_right(game_t *game)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = sfEvtKeyPressed;
    handler->key_code = sfKeyD;
    handler->handle_general = (handle_general_t)camera_move_right;
    game_add_event_handler(game, handler);
}
