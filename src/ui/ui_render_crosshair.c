/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** ui_render_crosshair
*/

#include <SFML/Graphics.h>
#include "game/game.h"
#include "renderer/renderer.h"
#include "ui/ui.h"

void ui_render_crosshair(game_t *game)
{
    int size = 30;
    int thickness = 3;
    sfColor color = sfColor_fromRGBA(255, 255, 255, 128);
    sfVector2f center = {game->renderer.window_size.x / 2,
        game->renderer.window_size.y / 2};
    sfRectangleShape *h = sfRectangleShape_create();
    sfRectangleShape *v = sfRectangleShape_create();

    if (!h || !v)
        return;
    sfRectangleShape_setSize(h, (sfVector2f){size, thickness});
    sfRectangleShape_setPosition(h,
        (sfVector2f){center.x - (size / 2.0f), center.y - (thickness / 2.0f)});
    sfRectangleShape_setFillColor(h, color);
    sfRectangleShape_setSize(v, (sfVector2f){thickness, size});
    sfRectangleShape_setPosition(v,
        (sfVector2f){center.x - (thickness / 2.0f), center.y - (size / 2.0f)});
    sfRectangleShape_setFillColor(v, color);
    sfRenderWindow_drawRectangleShape(game->renderer.window, h, NULL);
    sfRenderWindow_drawRectangleShape(game->renderer.window, v, NULL);
    sfRectangleShape_destroy(h);
    sfRectangleShape_destroy(v);
}
