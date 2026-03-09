/*
** EPITECH PROJECT, 2026
** block_face_render_border.c
** File description:
** Functions to render borders around block faces
*/
#include <SFML/Graphics.h>
#include <SFML/System.h>
#include <math.h>
#include "game/game.h"
#include "world/block.h"

static sfVector2f normalize_perpendicular(const sfVector2f *start,
    const sfVector2f *end,
    float thickness)
{
    sfVector2f perp = {-(end->y - start->y), end->x - start->x};
    float len = sqrt(perp.x * perp.x + perp.y * perp.y);

    if (len == 0)
        return (sfVector2f){0, 0};
    return (sfVector2f){(perp.x / len) * (thickness / 2.0f),
        (perp.y / len) * (thickness / 2.0f)};
}

static void append_thick_line(sfVertexArray *va,
    const sfVector2f *start,
    const sfVector2f *end,
    bool is_target)
{
    float thickness = is_target ? 2.0f : 1.0f;
    sfVector2f perp = normalize_perpendicular(start, end, thickness);
    sfVertex quad[4];
    sfUint8 alpha = is_target ? 255 : 25;

    if (perp.x == 0 && perp.y == 0)
        return;
    quad[0].position = (sfVector2f){start->x + perp.x, start->y + perp.y};
    quad[1].position = (sfVector2f){end->x + perp.x, end->y + perp.y};
    quad[2].position = (sfVector2f){end->x - perp.x, end->y - perp.y};
    quad[3].position = (sfVector2f){start->x - perp.x, start->y - perp.y};
    for (int i = 0; i < 4; i++) {
        quad[i].color = (sfColor){0, 0, 0, alpha};
        sfVertexArray_append(va, quad[i]);
    }
}

static void draw_edge_segment(sfVertexArray *va,
    block_face_t *face,
    int idx0,
    bool is_target)
{
    sfVertex *v0 = sfVertexArray_getVertex(face->vertices, idx0);
    sfVertex *v1 = sfVertexArray_getVertex(face->vertices, idx0 + 1);

    append_thick_line(va, &v0->position, &v1->position, is_target);
}

static void
draw_border_edges(sfVertexArray *va, block_face_t *face, bool is_target)
{
    int idx = 0;

    for (int col = 0; col < SUBDIVISIONS; col++)
        draw_edge_segment(va, face, col * 4, is_target);
    for (int row = 0; row < SUBDIVISIONS; row++) {
        idx = (row * SUBDIVISIONS + (SUBDIVISIONS - 1)) * 4 + 1;
        draw_edge_segment(va, face, idx, is_target);
    }
    for (int col = SUBDIVISIONS - 1; col >= 0; col--) {
        idx = ((SUBDIVISIONS - 1) * SUBDIVISIONS + col) * 4 + 2;
        draw_edge_segment(va, face, idx, is_target);
    }
    for (int row = SUBDIVISIONS - 1; row >= 0; row--) {
        idx = (row * SUBDIVISIONS) * 4 + 3;
        append_thick_line(va,
            &sfVertexArray_getVertex(face->vertices, idx)->position,
            &sfVertexArray_getVertex(face->vertices, idx - 3)->position,
            is_target);
    }
}

void block_face_render_border(game_t *game, block_face_t *face, bool is_target)
{
    sfVertexArray *va = sfVertexArray_create();
    sfRenderStates states = sfRenderStates_default();

    states.blendMode = sfBlendAlpha;
    sfVertexArray_setPrimitiveType(va, sfQuads);
    draw_border_edges(va, face, is_target);
    sfRenderWindow_drawVertexArray(game->renderer.window, va, &states);
    sfVertexArray_destroy(va);
}
