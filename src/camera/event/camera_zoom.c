/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** renderer_zoom
*/

#include "renderer/renderer.h"
#include <unistd.h>
#include "game/game.h"

static void camera_zoom(game_t *game, sfEvent *event)
{
    (void)event;
    if (event->mouseWheelScroll.delta < 0)
        game->camera.zoom *= 0.9f;
    else
        game->camera.zoom *= 1.1f;
}

void camera_register_zoom(game_t *game)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = sfEvtMouseWheelScrolled;
    handler->handle_general = (handle_general_t)camera_zoom;
    game_add_event_handler(game, handler);
}
