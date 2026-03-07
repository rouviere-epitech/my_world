/*
** EPITECH PROJECT, 2026
** tile_create.c
** File description:
** Function to create a tile
*/
#include <SFML/Graphics.h>
#include <SFML/Graphics/Color.h>
#include <stdlib.h>
#include "game/game.h"
#include "main.h"
#include "world/grid.h"
#include "world/tile.h"

static int tile_create_skeleton(tile_t *tile)
{
    sfVertex vertex;

    tile->skeleton = sfVertexArray_create();
    if (!tile->skeleton)
        return ERROR;
    sfVertexArray_setPrimitiveType(tile->skeleton, sfQuads);
    vertex.position.x = 0;
    vertex.position.y = 0;
    for (int i = 0; i < 4; i++) {
        vertex.color = i % 2 == 0 ? sfRed : sfGreen;
        sfVertexArray_append(tile->skeleton, vertex);
    }
    return SUCCESS;
}

static void tile_set_corners(grid_t *grid, tile_t *tile)
{
    int x = 0;
    int y = 0;

    for (int i = 0; i < 4; i++) {
        x = i == 0 || i == 3 ? tile->pos.x : tile->pos.x + 1;
        y = i < 2 ? tile->pos.y : tile->pos.y + 1;
        tile->corners[i] = &grid->points[grid_point_pos(grid, x, y)];
    }
}

tile_t *tile_create(game_t *game, int x, int y)
{
    tile_t *tile = malloc(sizeof(tile_t));

    if (!tile)
        return NULL;
    tile->pos.x = x;
    tile->pos.y = y;
    tile->pos.z = 0;
    tile->selected = 0;
    tile_set_corners(game->world.grid, tile);
    if (tile_create_skeleton(tile) == ERROR) {
        free(tile);
        return NULL;
    }
    tile_register_toggle_select(game, tile);
    return tile;
}
