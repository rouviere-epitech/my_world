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
    block_corner_t *corner = NULL;

    for (int i = 0; i < 8; i++) {
        corner = &block->corners[i];
        world_pos.x = corner->pos.x;
        world_pos.y = corner->pos.y;
        world_pos.z = corner->pos.z;
        corner->visible = renderer_is_point_visible(renderer, &world_pos);
        block->corners[i].projected_pos =
            renderer_project_point(renderer, &world_pos);
    }
}

static bool
is_face_front_facing(camera_t *camera, block_t *block, face_type_t type)
{
    sfVector3f dir = {camera->pos.x - (block->pos.x + 0.5f),
        camera->pos.y - (block->pos.y + 0.5f),
        camera->pos.z - (block->pos.z + 0.5f)};

    switch (type) {
        case FACE_FRONT:
            return dir.y < 0;
        case FACE_BACK:
            return dir.y > 0;
        case FACE_LEFT:
            return dir.x < 0;
        case FACE_RIGHT:
            return dir.x > 0;
        case FACE_BOTTOM:
            return dir.z < 0;
        case FACE_TOP:
            return dir.z > 0;
    }
}

static bool is_face_corners_visible(block_face_t *face)
{
    for (int i = 0; i < 4; i++) {
        if (face->corners[i]->visible)
            return true;
    }
    return false;
}

static void update_faces(game_t *game, block_t *block)
{
    block_face_t *face = NULL;
    sfVertex *vertex = NULL;
    bool projected_corners = false;

    for (int i = 0; i < 6; i++) {
        face = &block->faces[i];
        if (face->occluded)
            continue;
        face->front_facing =
            is_face_front_facing(game->renderer.camera, block, face->type);
        if (!face->front_facing)
            continue;
        if (!projected_corners) {
            project_corners(&game->renderer, block);
            projected_corners = true;
        }
        face->visible = is_face_corners_visible(face);
        if (!face->visible)
            continue;
        for (int j = 0; j < 4; j++) {
            vertex = sfVertexArray_getVertex(face->vertices, j);
            vertex->position = face->corners[j]->projected_pos;
        }
    }
}

void block_update(game_t *game, block_t *block)
{
    update_faces(game, block);
}
