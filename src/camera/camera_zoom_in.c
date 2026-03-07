/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** renderer_zoom_in
*/

#include "renderer/renderer.h"
#include <unistd.h>
#include "game/game.h"

void camera_zoom_in(game_t *game, sfEvent *event)
{
    sfView *view = sfRenderWindow_getView(game->renderer.window);
    sfVector2f zoom = {0.9f, 0.9f};
    sfView_zoom(view, zoom.x);
    sfRenderWindow_setView(game->renderer.window, view);
    write(1, "Zoomed in\n", 10);
}
