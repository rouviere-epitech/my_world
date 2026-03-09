/*
** EPITECH PROJECT, 2026
** block_face_update.c
** File description:
** Functions to update block faces
*/
#include <SFML/System.h>
#include "game/game.h"
#include "renderer/renderer.h"
#include "world/block.h"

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

static sfVector3f interpolate_edge_3d(sfVector3f *p0, sfVector3f *p1, float t)
{
    return (sfVector3f){p0->x * (1 - t) + p1->x * t,
        p0->y * (1 - t) + p1->y * t,
        p0->z * (1 - t) + p1->z * t};
}

static sfVector3f corner_to_vector3f(block_corner_t *corner)
{
    return (sfVector3f){corner->pos.x, corner->pos.y, corner->pos.z};
}

static sfVector2f interpolate_quad_perspective(game_t *game,
    block_corner_t **corners,
    float u,
    float v)
{
    sfVector3f corner0 = corner_to_vector3f(corners[0]);
    sfVector3f corner1 = corner_to_vector3f(corners[1]);
    sfVector3f corner2 = corner_to_vector3f(corners[2]);
    sfVector3f corner3 = corner_to_vector3f(corners[3]);
    sfVector3f bottom = interpolate_edge_3d(&corner0, &corner1, u);
    sfVector3f top = interpolate_edge_3d(&corner3, &corner2, u);
    sfVector3f pos_3d = interpolate_edge_3d(&bottom, &top, v);
    sfVector2f projected;

    renderer_project_point(&game->renderer, &pos_3d, &projected);
    return projected;
}

static void update_quad_vertices(game_t *game,
    block_face_t *face,
    sfVector2u *pos,
    int *vert_idx)
{
    float step = 1.0f / SUBDIVISIONS;
    float u[2] = {pos->y * step, (pos->y + 1) * step};
    float v[2] = {pos->x * step, (pos->x + 1) * step};
    sfVertex *vertex = NULL;
    sfVector2f position = {0, 0};

    for (int i = 0; i < 4; i++) {
        position = interpolate_quad_perspective(game,
            face->corners,
            u[i == 0 || i == 3 ? 0 : 1],
            v[i == 0 || i == 1 ? 0 : 1]);
        vertex = sfVertexArray_getVertex(face->vertices, *vert_idx);
        (*vert_idx)++;
        vertex->position = position;
    }
}

void block_face_update(game_t *game, block_t *block, block_face_t *face)
{
    sfVector2u pos = {0, 0};
    int vert_idx = 0;

    if (face->occluded)
        return;
    face->front_facing =
        is_face_front_facing(game->renderer.camera, block, face->type);
    if (!face->front_facing)
        return;
    face->visible = is_face_corners_visible(face);
    if (!face->visible)
        return;
    for (pos.x = 0; pos.x < SUBDIVISIONS; pos.x++) {
        for (pos.y = 0; pos.y < SUBDIVISIONS; pos.y++) {
            update_quad_vertices(game, face, &pos, &vert_idx);
        }
    }
}
