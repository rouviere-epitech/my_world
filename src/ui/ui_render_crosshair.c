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
    sfVertex line1[] = {
        {{center.x - 20, center.y}, sfBlack, {0, 0}},
        {{center.x + 20, center.y}, sfBlack, {0, 0}}
    };
    sfVertex line2[] = {
        {{center.x, center.y - 20}, sfBlack, {0, 0}},
        {{center.x, center.y + 20}, sfBlack, {0, 0}}
    };

    sfRenderWindow_drawPrimitives(game->renderer.window, line1, 2, sfLines,
        NULL);
    sfRenderWindow_drawPrimitives(game->renderer.window, line2, 2, sfLines,
        NULL);
}
