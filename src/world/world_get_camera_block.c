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

static block_t *
world_get_block_from_ray(game_t *game, sfVector3f *origin, sfVector3f *forward)
{
    vector3i_t voxel = get_block_pos_from_vector(origin);
    vector3i_t origin_block = voxel;
    block_t *block = NULL;
    sfVector3f pos = {0, 0, 0};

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

block_t *world_get_camera_block(game_t *game)
{
    camera_t *cam = game->renderer.camera;
    sfVector3f forward = camera_get_forward(cam);

    return world_get_block_from_ray(game, &cam->pos, &forward);
}
