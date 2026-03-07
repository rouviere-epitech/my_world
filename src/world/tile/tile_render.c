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

static void draw_border_segment(game_t *game,
    const sfVector2f *p1,
    const sfVector2f *p2)
{
    sfRectangleShape *line = sfRectangleShape_create();
    sfVector2f delta;
    float length;

    delta.x = p2->x - p1->x;
    delta.y = p2->y - p1->y;
    length = sqrt(delta.x * delta.x + delta.y * delta.y);
    sfRectangleShape_setSize(line, (sfVector2f){length, 2});
    sfRectangleShape_setPosition(line, *p1);
    sfRectangleShape_setRotation(line, atan2(delta.y, delta.x) * 180 / 3.14159);
    sfRectangleShape_setFillColor(line, sfWhite);
    sfRenderWindow_drawRectangleShape(game->renderer.window, line, NULL);
    sfRectangleShape_destroy(line);
}

static void draw_selection_border(game_t *game, tile_t *tile)
{
    sfVector2f p1;
    sfVector2f p2;
    int next;

    for (int i = 0; i < 4; i++) {
        next = (i + 1) % 4;
        p1 = tile->corners[i]->projected_pos;
        p2 = tile->corners[next]->projected_pos;
        draw_border_segment(game, &p1, &p2);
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
