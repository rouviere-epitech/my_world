/*
** EPITECH PROJECT, 2026
** block_render.c
** File description:
** Block rendering functions
*/
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>
#include "game/game.h"
#include "main.h"
#include "world/block.h"
#include "world/contracts.h"

static void block_render_face_border(game_t *game, block_face_t *face)
{
    sfVertex border_vertices[5];
    sfVertex *vertex = NULL;

    for (int i = 0; i < 4; i++) {
        vertex = sfVertexArray_getVertex(face->vertices, i);
        border_vertices[i].position = vertex->position;
        border_vertices[i].color = sfBlack;
    }
    border_vertices[4].position = border_vertices[0].position;
    border_vertices[4].color = sfBlack;
    sfRenderWindow_drawPrimitives(game->renderer.window,
        border_vertices,
        5,
        sfLinesStrip,
        NULL);
}

int block_render(game_t *game, block_t *block)
{
    block_face_t *face = NULL;
    sfRenderWindow *window = game->renderer.window;

    for (int i = 0; i < 6; i++) {
        face = &block->faces[i];
        if (!face->vertices || face->occluded || !face->visible ||
            !face->front_facing)
            continue;
        sfRenderWindow_drawVertexArray(window, face->vertices, &face->states);
        block_render_face_border(game, &block->faces[i]);
    }
    return SUCCESS;
}
