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
    sfVector3f pos;
    block_corner_t *corner = NULL;

    for (int i = 0; i < 8; i++) {
        corner = &block->corners[i];
        pos.x = corner->pos.x;
        pos.y = corner->pos.y;
        pos.z = corner->pos.z;
        renderer_project_point(renderer,
            &pos,
            &block->corners[i].projected_pos);
    }
}

static bool
is_face_front_facing(camera_t *camera, block_t *block, face_type_t type)
{
    sfVector3f dir = {camera->pos.x - (block->pos.x),
        camera->pos.y - (block->pos.y),
        camera->pos.z - (block->pos.z)};

    switch (type) {
        case FACE_BOTTOM:
            return dir.z < 0;
        case FACE_TOP:
            return dir.z > 1;
        case FACE_FRONT:
            return dir.y < 0;
        case FACE_BACK:
            return dir.y > 1;
        case FACE_LEFT:
            return dir.x < 0;
        case FACE_RIGHT:
            return dir.x > 1;
    }
}

static bool is_face_corners_visible(block_face_t *face)
{
    bool visible = false;

    for (int i = 0; i < 4; i++) {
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
    for (int j = 0; j < 4; j++) {
        vertex = sfVertexArray_getVertex(face->vertices, j);
        vertex->position = face->corners[j]->projected_pos;
    }
}

static bool all_corners_hidden(renderer_t *renderer, block_t *block)
{
    block_corner_t *corner = NULL;
    sfVector3f pos;
    bool res = true;

    for (int i = 0; i < 8; i++) {
        corner = &block->corners[i];
        pos.x = corner->pos.x;
        pos.y = corner->pos.y;
        pos.z = corner->pos.z;
        corner->visible = renderer_is_point_visible(renderer, &pos);
        if (corner->visible)
            res = false;
    }
    return res;
}

void block_update(game_t *game, block_t *block)
{
    block->has_visible_faces = !all_corners_hidden(&game->renderer, block);
    block->camera_depth = block_calculate_depth(block, game->renderer.camera);
    if (!block->has_visible_faces)
        return;
    project_corners(&game->renderer, block);
    for (int i = 0; i < 6; i++)
        update_faces(game, block, &block->faces[i]);
}
