/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** ui_render_crosshair
*/

#include "ui/ui.h"
#include "game/game.h"
#include <SFML/Graphics.h>
#include "renderer/renderer.h"

void ui_render_crosshair(game_t *game)
{
    sfVector2f center = {game->renderer.window_size.x / 2,
        game->renderer.window_size.y / 2};
    sfRectangleShape *h = sfRectangleShape_create();
    sfRectangleShape *v = sfRectangleShape_create();

    if (!h || !v)
        return;
    sfRectangleShape_setSize(h, (sfVector2f){40, 10});
    sfRectangleShape_setPosition(h, (sfVector2f){center.x - 20, center.y - 5});
    sfRectangleShape_setFillColor(h, sfBlack);
    sfRectangleShape_setSize(v, (sfVector2f){10, 40});
    sfRectangleShape_setPosition(v, (sfVector2f){center.x - 5, center.y - 20});
    sfRectangleShape_setFillColor(v, sfBlack);
    sfRenderWindow_drawRectangleShape(game->renderer.window, h, NULL);
    sfRenderWindow_drawRectangleShape(game->renderer.window, v, NULL);
    sfRectangleShape_destroy(h);
    sfRectangleShape_destroy(v);
}
