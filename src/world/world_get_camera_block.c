/*
** EPITECH PROJECT, 2026
** world_get_camera_block.c
** File description:
** Function to get the block the camera is looking at
*/
#include <SFML/System/Vector3.h>
#include <math.h>
#include "camera/camera.h"
#include "game/game.h"
#include "utils.h"
#include "vector3i.h"
#include "world/block.h"
#include "world/contracts.h"
#include "world/world.h"

static block_t *world_get_block_from_ray(game_t *game,
    sfVector3f *origin,
    sfVector3f *direction)
{
    block_t *block = NULL;
    vector3i_t voxel;
    vector3i_t origin_block;
    float t = 0.0f;
    float step_size = 0.1f;

    voxel.x = (int)floorf(origin->x);
    voxel.y = (int)floorf(origin->y);
    voxel.z = (int)floorf(origin->z);
    origin_block = voxel;
    while (t < 16.0f) {
        t += step_size;
        voxel.x = (int)floorf(origin->x + direction->x * t);
        voxel.y = (int)floorf(origin->y + direction->y * t);
        voxel.z = (int)floorf(origin->z + direction->z * t);
        if (voxel.x == origin_block.x && voxel.y == origin_block.y &&
            voxel.z == origin_block.z)
            continue;
        block = world_get_block_at(&game->world, &voxel);
        if (block)
            return block;
    }
    return NULL;
}

block_t *world_get_camera_block(game_t *game)
{
    camera_t *camera = game->renderer.camera;
    sfVector3f forward = {0.0f, 1.0f, 0.0f};
    sfVector3f ray_angles = {-camera->angle.x,
        camera->angle.y,
        camera->angle.z};
    sfVector3f direction = rotate_yaw_pitch(&forward, &ray_angles);

    return world_get_block_from_ray(game, &camera->world_pos, &direction);
}
