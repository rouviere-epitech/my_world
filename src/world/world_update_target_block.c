/*
** EPITECH PROJECT, 2026
** world_update_target_block.c
** File description:
** Function to update the target block the camera is looking at
*/
#include <SFML/System/Vector3.h>
#include <math.h>
#include "camera/camera.h"
#include "game/game.h"
#include "vector3i.h"
#include "world/block.h"
#include "world/contracts.h"
#include "world/world.h"

static vector3i_t get_block_pos_from_vector(sfVector3f *vector)
{
    vector3i_t block_pos;

    block_pos.x = (int)floorf(vector->x);
    block_pos.y = (int)floorf(vector->y);
    block_pos.z = (int)floorf(vector->z);
    return block_pos;
}

static void handle_next_ray_step(vector3i_t *voxel,
    sfVector3f *tMax,
    sfVector3f *tDelta,
    vector3i_t *step)
{
    if (tMax->x < tMax->y && tMax->x < tMax->z) {
        voxel->x += step->x;
        tMax->x += tDelta->x;
    } else if (tMax->y < tMax->z) {
        voxel->y += step->y;
        tMax->y += tDelta->y;
    } else {
        voxel->z += step->z;
        tMax->z += tDelta->z;
    }
}

static sfVector3f
get_initial_t_max(sfVector3f *origin, sfVector3f *dir, vector3i_t *voxel)
{
    sfVector3f tMax;
    float vx = voxel->x + (dir->x > 0);
    float vy = voxel->y + (dir->y > 0);
    float vz = voxel->z + (dir->z > 0);

    tMax.x = (vx - origin->x) / dir->x;
    tMax.y = (vy - origin->y) / dir->y;
    tMax.z = (vz - origin->z) / dir->z;
    return tMax;
}

static block_t *
world_get_block_from_ray(game_t *game, sfVector3f *origin, sfVector3f *dir)
{
    vector3i_t voxel = get_block_pos_from_vector(origin);
    vector3i_t step = {dir->x > 0 ? 1 : -1,
        dir->y > 0 ? 1 : -1,
        dir->z > 0 ? 1 : -1};
    sfVector3f tMax = get_initial_t_max(origin, dir, &voxel);
    sfVector3f tDelta;
    block_t *block = NULL;

    tDelta.x = fabsf(1.0f / dir->x);
    tDelta.y = fabsf(1.0f / dir->y);
    tDelta.z = fabsf(1.0f / dir->z);
    for (int i = 0; i < 128; i++) {
        block = world_get_block_at(&game->world, &voxel);
        if (block)
            return block;
        handle_next_ray_step(&voxel, &tMax, &tDelta, &step);
    }
    return NULL;
}

static face_type_t
get_face_from_ray(sfVector3f *origin, sfVector3f *forward, vector3i_t *block)
{
    float tx0 = (block->x - origin->x) / forward->x;
    float tx1 = (block->x + 1 - origin->x) / forward->x;
    float ty0 = (block->y - origin->y) / forward->y;
    float ty1 = (block->y + 1 - origin->y) / forward->y;
    float tz0 = (block->z - origin->z) / forward->z;
    float tz1 = (block->z + 1 - origin->z) / forward->z;
    float tmin =
        fmaxf(fmaxf(fminf(tx0, tx1), fminf(ty0, ty1)), fminf(tz0, tz1));

    if (tmin == fminf(tx0, tx1))
        return forward->x > 0 ? FACE_LEFT : FACE_RIGHT;
    if (tmin == fminf(ty0, ty1))
        return forward->y > 0 ? FACE_FRONT : FACE_BACK;
    return forward->z > 0 ? FACE_BOTTOM : FACE_TOP;
}

void world_update_target_block(game_t *game)
{
    camera_t *cam = game->renderer.camera;
    sfVector3f forward;
    block_t *block = NULL;
    int face_index = 0;

    camera_get_forward(cam, &forward);
    block = world_get_block_from_ray(game, &cam->pos, &forward);
    game->world.target_block = block;
    if (block) {
        face_index = get_face_from_ray(&cam->pos, &forward, &block->pos);
        game->world.target_face = &block->faces[face_index];
    }
}
