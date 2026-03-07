/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** camera_move_right
*/

#include "renderer/renderer.h"
#include <unistd.h>
#include "game/game.h"

void camera_move_right(game_t *game, sfEvent *event)
{
    sfView *view = sfRenderWindow_getView(game->renderer.window);
    sfVector2f center = sfView_getCenter(view);

    center.x += 10;
    sfView_setCenter(view, center);
    sfRenderWindow_setView(game->renderer.window, view);
    write(1, "Camera moved right\n", 19);
}
