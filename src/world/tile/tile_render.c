/*
** EPITECH PROJECT, 2026
** tile_render
** File description:
** Function to render a tile
*/

#include <SFML/Graphics.h>
#include <math.h>
#include "game/game.h"
#include "renderer/renderer.h"
#include "world/grid.h"
#include "world/tile.h"

static void draw_selection_border(game_t *game, tile_t *tile)
{
    sfVertex border[4];

    for (int i = 0; i < 4; i++) {
        int next = (i + 1) % 4;
        sfVector2f p1 = tile->corners[i]->projected_pos;
        sfVector2f p2 = tile->corners[next]->projected_pos;
        sfRectangleShape *line = sfRectangleShape_create();
        sfVector2f delta = {p2.x - p1.x, p2.y - p1.y};
        float length = sqrt(delta.x * delta.x + delta.y * delta.y);
        sfRectangleShape_setSize(line, (sfVector2f){length, 2});
        sfRectangleShape_setPosition(line, p1);
        sfRectangleShape_setRotation(line,
            atan2(delta.y, delta.x) * 180 / 3.14159);
        sfRectangleShape_setFillColor(line, sfWhite);

        sfRenderWindow_drawRectangleShape(game->renderer.window, line, NULL);
        sfRectangleShape_destroy(line);
    }
}

void tile_render(game_t *game, tile_t *tile)
{
    if (!tile || !tile->skeleton)
        return;
    sfRenderWindow_drawVertexArray(game->renderer.window, tile->skeleton, NULL);
    if (tile->selected)
        draw_selection_border(game, tile);
}
