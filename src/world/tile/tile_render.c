/*
** EPITECH PROJECT, 2026
** tile_render
** File description:
** Function to render a tile
*/

#include "game/game.h"
#include "renderer/renderer.h"
#include "world/tile.h"

void tile_render(game_t *game, tile_t *tile)
{
    if (!tile || !tile->skeleton)
        return;
    sfRenderWindow_drawVertexArray(game->renderer.window, tile->skeleton, NULL);
}
