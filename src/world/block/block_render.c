/*
** EPITECH PROJECT, 2026
** block_render.c
** File description:
** Block rendering functions
*/
#include <SFML/Graphics.h>
#include <SFML/System/Vector2.h>
#include <math.h>
#include "game/game.h"
#include "main.h"
#include "world/block.h"
#include "world/contracts.h"

static void append_thick_line(sfVertexArray *va,
    const sfVector2f *start,
    const sfVector2f *end,
    bool is_target)
{
    float thickness = is_target ? 2.0f : 1.0f;
    sfUint8 alpha = is_target ? 255 : 25;
    sfVector2f perp = {-(end->y - start->y), end->x - start->x};
    float len = sqrt(perp.x * perp.x + perp.y * perp.y);
    sfVertex quad[4];

    if (len == 0)
        return;
    perp.x = (perp.x / len) * (thickness / 2.0f);
    perp.y = (perp.y / len) * (thickness / 2.0f);
    quad[0].position = (sfVector2f){start->x + perp.x, start->y + perp.y};
    quad[1].position = (sfVector2f){end->x + perp.x, end->y + perp.y};
    quad[2].position = (sfVector2f){end->x - perp.x, end->y - perp.y};
    quad[3].position = (sfVector2f){start->x - perp.x, start->y - perp.y};
    for (int i = 0; i < 4; i++)
        quad[i].color = (sfColor){0, 0, 0, alpha};
    for (int i = 0; i < 4; i++)
        sfVertexArray_append(va, quad[i]);
}

static void
block_render_face_border(game_t *game, block_face_t *face, bool is_target)
{
    sfVertexArray *va = sfVertexArray_create();
    sfVertex *v0;
    sfVertex *v1;
    sfRenderStates states = sfRenderStates_default();

    states.blendMode = sfBlendAlpha;
    sfVertexArray_setPrimitiveType(va, sfQuads);
    for (int i = 0; i < 4; i++) {
        v0 = sfVertexArray_getVertex(face->vertices, i);
        v1 = sfVertexArray_getVertex(face->vertices, (i + 1) % 4);
        append_thick_line(va, &v0->position, &v1->position, is_target);
    }
    sfRenderWindow_drawVertexArray(game->renderer.window, va, &states);
    sfVertexArray_destroy(va);
}

int block_render(game_t *game, block_t *block)
{
    block_face_t *face = NULL;
    sfRenderWindow *window = game->renderer.window;
    bool is_target = game->world.target_block == block;

    if (!block->has_visible_faces)
        return SUCCESS;
    for (int i = 0; i < 6; i++) {
        face = &block->faces[i];
        if (!face->vertices || face->occluded || !face->visible ||
            !face->front_facing)
            continue;
        sfRenderWindow_drawVertexArray(window, face->vertices, &face->states);
        block_render_face_border(game, &block->faces[i], is_target);
    }
    return SUCCESS;
}
