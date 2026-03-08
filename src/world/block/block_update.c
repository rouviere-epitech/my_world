/*
** EPITECH PROJECT, 2026
** block_update.c
** File description:
** Block update functions, including projection and face updates
*/
#include "camera/camera.h"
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

static bool
is_face_front_facing(camera_t *camera, block_t *block, face_type_t type)
{
    switch (type) {
        case FACE_FRONT:
            return camera->pos.y < block->pos.y;
        case FACE_BACK:
            return camera->pos.y > block->pos.y + 1;
        case FACE_LEFT:
            return camera->pos.x < block->pos.x;
        case FACE_RIGHT:
            return camera->pos.x > block->pos.x + 1;
        case FACE_BOTTOM:
            return camera->pos.z < block->pos.z;
        case FACE_TOP:
            return camera->pos.z > block->pos.z + 1;
    }
    return false;
}

static void update_faces(camera_t *camera, block_t *block)
{
    block_face_t *face = NULL;
    sfVertex *vertex = NULL;

    for (int i = 0; i < 6; i++) {
        face = &block->faces[i];
        face->front_facing = is_face_front_facing(camera, block, face->type);
        for (int j = 0; j < 4; j++) {
            vertex = sfVertexArray_getVertex(face->vertices, j);
            vertex->position = face->corners[j]->projected_pos;
        }
    }
}

void block_update(game_t *game, block_t *block)
{
    project_corners(&game->renderer, block);
    update_faces(&game->camera, block);
}
