/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** renderer_zoom_out
*/

#include "renderer/renderer.h"
#include <unistd.h>
#include "game/game.h"

static void camera_zoom_out(game_t *game, sfEvent *event)
{
    (void)event;
    sfView *view = sfRenderWindow_getView(game->renderer.window);
    sfVector2f zoom = {1.1f, 1.1f};
    sfView_zoom(view, zoom.x);
    sfRenderWindow_setView(game->renderer.window, view);
    write(1, "Zoomed out\n", 11);
}

void camera_register_zoom_out(game_t *game)
{
    event_handler_t *handler = event_handler_create();

    if (!handler)
        return;
    handler->type = EVENT_HANDLER_TYPE_GENERAL;
    handler->event_type = sfEvtKeyPressed;
    handler->key_code = sfKeySubtract;
    handler->handle_general = (handle_general_t)camera_zoom_out;
    game_add_event_handler(game, handler);
}
