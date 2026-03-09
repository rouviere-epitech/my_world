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

static void get_block_pos_from_vector(sfVector3f *vector, vector3i_t *block_pos)
{
    block_pos->x = (int)floorf(vector->x);
    block_pos->y = (int)floorf(vector->y);
    block_pos->z = (int)floorf(vector->z);
}

static block_t *
world_get_block_from_ray(game_t *game, sfVector3f *origin, sfVector3f *forward)
{
    vector3i_t voxel;
    vector3i_t origin_block;
    block_t *block = NULL;
    sfVector3f pos = {0, 0, 0};

    get_block_pos_from_vector(origin, &voxel);
    origin_block = voxel;
    for (float t = 0.0f; !block && t < 8.0f; t += 0.1f) {
        pos.x = origin->x + forward->x * t;
        pos.y = origin->y + forward->y * t;
        pos.z = origin->z + forward->z * t;
        voxel.x = (int)floorf(pos.x);
        voxel.y = (int)floorf(pos.y);
        voxel.z = (int)floorf(pos.z);
        if (voxel.x == origin_block.x && voxel.y == origin_block.y &&
            voxel.z == origin_block.z)
            continue;
        block = world_get_block_at(&game->world, &voxel);
    }
    return block;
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
