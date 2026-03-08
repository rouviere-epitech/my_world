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

static void
project_corners(game_t *game, block_t *block, sfVector2f projected_corners[8])
{
    sfVector3f corners[8] = {{0, 0, 0},
        {1, 0, 0},
        {1, 1, 0},
        {0, 1, 0},
        {0, 0, 1},
        {1, 0, 1},
        {1, 1, 1},
        {0, 1, 1}};

    for (int i = 0; i < 8; i++) {
        sfVector3f world_pos = {block->pos.x + corners[i].x,
            block->pos.y + corners[i].y,
            block->pos.z + corners[i].z};
        projected_corners[i] =
            renderer_project_point(&game->renderer, &world_pos);
    }
}

static void update_faces(block_t *block, sfVector2f corners[8])
{
    for (int i = 0; i < 6; i++) {
        sfVertexArray *face = block->faces[i];
        for (int j = 0; j < 4; j++) {
            sfVertex *vertex = sfVertexArray_getVertex(face, j);
            int corner_index = (i * 4 + j) % 8;
            vertex->position = corners[corner_index];
        }
    }
}

int block_render(game_t *game, block_t *block)
{
    sfVector2f projected_corners[8];

    project_corners(game, block, projected_corners);
    update_faces(block, projected_corners);
    for (int i = 0; i < 6; i++) {
        if (block->faces[i])
            sfRenderWindow_drawVertexArray(game->renderer.window,
                block->faces[i],
                NULL);
    }
    return SUCCESS;
}
