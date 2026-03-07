/*
** EPITECH PROJECT, 2026
** tile_create.c
** File description:
** Function to create a tile
*/
#include <SFML/Graphics.h>
#include <SFML/Graphics/Color.h>
#include <stdlib.h>
#include "main.h"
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

tile_t *tile_create(int x, int y)
{
    tile_t *tile = malloc(sizeof(tile_t));

    if (!tile)
        return NULL;
    tile->pos.x = x;
    tile->pos.y = y;
    tile->pos.z = 0;
    tile->selected = 0;
    if (tile_create_skeleton(tile) == ERROR) {
        free(tile);
        return NULL;
    }
    return tile;
}
