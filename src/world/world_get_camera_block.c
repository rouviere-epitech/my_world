/*
** EPITECH PROJECT, 2026
** world_get_camera_block.c
** File description:
** Function to get the block the camera is looking at
*/
#include <SFML/System/Vector3.h>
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
    vector3i_t voxel = get_block_pos(origin);
    vector3i_t origin_block = voxel;
    vector3i_t step = get_ray_step(direction);
    sfVector3f tMax = get_ray_tMax(origin, direction, &step);
    sfVector3f tDelta = get_ray_tDelta(direction);

    while (vector3i_distance(&voxel, &origin_block) < 64) {
        block = world_get_block_at(&game->world, &voxel);
        if (block)
            return block;
        calcualte_ray_next_step(&voxel, &step, &tMax, &tDelta);
    }
    return NULL;
}

block_t *world_get_camera_block(game_t *game)
{
    return world_get_block_from_ray(game,
        &game->camera.pos,
        &game->camera.angle);
}
