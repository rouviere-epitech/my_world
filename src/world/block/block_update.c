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

static bool is_corner_behind_camera(renderer_t *renderer,
    block_corner_t *corner)
{
    sfVector3f forward = {0.0f, 0.0f, 0.0f};
    float depth = 0.0f;
    sfVector3f to_corner = {corner->pos.x - renderer->camera->pos.x,
        corner->pos.y - renderer->camera->pos.y,
        corner->pos.z - renderer->camera->pos.z};

    camera_get_forward(renderer->camera, &forward);
    depth = to_corner.x * forward.x + to_corner.y * forward.y +
            to_corner.z * forward.z;
    return depth < 0.1f;
}

static void project_corners(renderer_t *renderer, block_t *block)
{
    sfVector3f pos;
    block_corner_t *corner = NULL;

    for (int i = 0; i < 8; i++) {
        corner = &block->corners[i];
        pos.x = corner->pos.x;
        pos.y = corner->pos.y;
        pos.z = corner->pos.z;
        corner->behind_camera = is_corner_behind_camera(renderer, corner);
        corner->visible = renderer_is_point_visible(renderer, &pos);
        renderer_project_point(renderer,
            &pos,
            &block->corners[i].projected_pos);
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
    bool visible = false;

    for (int i = 0; i < 4; i++) {
        if (face->corners[i]->behind_camera)
            return false;
        if (face->corners[i]->visible)
            visible = true;
    }
    return visible;
}

static void update_faces(game_t *game, block_t *block, block_face_t *face)
{
    sfVertex *vertex = NULL;

    if (face->occluded)
        return;
    face->front_facing =
        is_face_front_facing(game->renderer.camera, block, face->type);
    if (!face->front_facing)
        return;
    face->visible = is_face_corners_visible(face);
    if (!face->visible)
        return;
    block->has_visible_faces = true;
    for (int j = 0; j < 4; j++) {
        vertex = sfVertexArray_getVertex(face->vertices, j);
        vertex->position = face->corners[j]->projected_pos;
    }
}

void block_update(game_t *game, block_t *block)
{
    block->has_visible_faces = false;
    project_corners(&game->renderer, block);
    for (int i = 0; i < 6; i++)
        update_faces(game, block, &block->faces[i]);
    block->camera_depth = block_calculate_depth(block, game->renderer.camera);
}
