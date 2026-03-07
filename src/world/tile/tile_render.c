/*
** EPITECH PROJECT, 2026
** tile_render
** File description:
** Function to render a tile
*/

#include <SFML/Graphics.h>
#include "game/game.h"
#include "renderer/renderer.h"
#include "world/grid.h"
#include "world/tile.h"

static void draw_selection_border(game_t *game, tile_t *tile)
{
    sfVertex border[4];

    for (int i = 0; i < 4; i++) {
        border[i].position = tile->corners[i]->projected_pos;
        border[i].color = sfWhite;
    }
    sfRenderWindow_drawPrimitives(game->renderer.window,
        border,
        4,
        sfLineStrip,
        NULL);
}

void tile_render(game_t *game, tile_t *tile)
{
    if (!tile || !tile->skeleton)
        return;
    sfRenderWindow_drawVertexArray(game->renderer.window, tile->skeleton, NULL);
    if (tile->selected)
        draw_selection_border(game, tile);
}
