/*
** EPITECH PROJECT, 2026
** block_update.c
** File description:
** Block update functions, including projection and face updates
*/
#include "game/game.h"
#include "renderer/renderer.h"
#include "world/block.h"

static void
project_corners(game_t *game, block_t *block, sfVector2f projected_corners[8])
{
    sfVector3f world_pos = {0, 0, 0};
    sfVector3f corners[8] = {{0, 0, 0},
        {1, 0, 0},
        {1, 1, 0},
        {0, 1, 0},
        {0, 0, 1},
        {1, 0, 1},
        {1, 1, 1},
        {0, 1, 1}};

    for (int i = 0; i < 8; i++) {
        world_pos.x = block->pos.x + corners[i].x;
        world_pos.y = block->pos.y + corners[i].y;
        world_pos.z = block->pos.z + corners[i].z;
        projected_corners[i] =
            renderer_project_point(&game->renderer, &world_pos);
    }
}

static void update_faces(block_t *block, sfVector2f corners[8])
{
    sfVertex *vertex = NULL;
    int face_indices[6][4] = {
        {0, 1, 2, 3},
        {4, 5, 6, 7},
        {0, 1, 5, 4},
        {3, 2, 6, 7},
        {0, 3, 7, 4},
        {1, 2, 6, 5},
    };

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 4; j++) {
            vertex = sfVertexArray_getVertex(block->faces[i], j);
            vertex->position = corners[face_indices[i][j]];
        }
    }
}

void block_update(game_t *game, block_t *block)
{
    sfVector2f projected_corners[8];

    project_corners(game, block, projected_corners);
    update_faces(block, projected_corners);
}
