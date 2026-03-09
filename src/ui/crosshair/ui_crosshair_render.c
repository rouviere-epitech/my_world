/*
** EPITECH PROJECT, 2026
** ui_crosshair_render.c
** File description:
** Function to render the crosshair UI element at the center of the screen
*/
#include <SFML/Graphics.h>
#include "game/game.h"
#include "renderer/renderer.h"
#include "ui/crosshair.h"

void ui_crosshair_render(game_t *game, crosshair_t *crosshair)
{
    sfVector2f center = {game->renderer.window_size.x / 2.0f,
        game->renderer.window_size.y / 2.0f};

    sfRectangleShape_setPosition(crosshair->horizontal,
        (sfVector2f){center.x - (crosshair->size / 2.0f),
            center.y - (crosshair->thickness / 2.0f)});
    sfRectangleShape_setPosition(crosshair->vertical,
        (sfVector2f){center.x - (crosshair->thickness / 2.0f),
            center.y - (crosshair->size / 2.0f)});
    sfRenderWindow_drawRectangleShape(game->renderer.window,
        crosshair->horizontal,
        NULL);
    sfRenderWindow_drawRectangleShape(game->renderer.window,
        crosshair->vertical,
        NULL);
}
