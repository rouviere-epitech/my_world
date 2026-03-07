/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** camera_move_up
*/

#include "renderer/renderer.h"
#include <unistd.h>
#include "game/game.h"
#include "main.h"

static int camera_move_up(game_t *game, sfEvent *event)
{
    (void)event;
    game->renderer.camera->pos.y += 10;
    write(1, "Camera moved up\n", 16);
    return SUCCESS;
}

void camera_register_move_up(game_t *game)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = sfEvtKeyPressed;
    handler->key_code = sfKeyZ;
    handler->handle_general = camera_move_up;
    game_add_event_handler(game, handler);
}
