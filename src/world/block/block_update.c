/*
** EPITECH PROJECT, 2026
** block_update.c
** File description:
** Block update functions, including projection and face updates
*/
#include "game/game.h"
#include "renderer/renderer.h"
#include "world/block.h"

static void project_corners(renderer_t *renderer, block_t *block)
{
    sfVector3f world_pos;

    for (int i = 0; i < 8; i++) {
        world_pos.x = block->corners[i].pos.x;
        world_pos.y = block->corners[i].pos.y;
        world_pos.z = block->corners[i].pos.z;
        block->corners[i].projected_pos =
            renderer_project_point(renderer, &world_pos);
    }
}

static void update_faces(block_t *block)
{
    sfVertex *vertex = NULL;

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 4; j++) {
            vertex = sfVertexArray_getVertex(block->faces[i].vertices, j);
            vertex->position = block->faces[i].corners[j]->projected_pos;
        }
    }
}

void block_update(game_t *game, block_t *block)
{
    project_corners(&game->renderer, block);
    update_faces(block);
}
