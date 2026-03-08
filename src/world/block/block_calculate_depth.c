/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** block_calculate_depth
*/

#include "world/block.h"
#include "camera/camera.h"
#include "SFML/System/Vector3.h"
#include <math.h>

float block_calculate_depth(const block_t *block, const camera_t *camera)
{
    sfVector3f block_center;
    sfVector3f vector;
    float depth = 0.0f;
    sfVector3f camera_direction;

    block_center.x = (float)block->pos.x + 0.5f;
    block_center.y = (float)block->pos.y + 0.5f;
    block_center.z = (float)block->pos.z + 0.5f;
    vector.x = block_center.x - camera->pos.x;
    vector.y = block_center.y - camera->pos.y;
    vector.z = block_center.z - camera->pos.z;
    camera_direction.x = cosf(camera->angle.x) * cosf(camera->angle.y);
    camera_direction.y = sinf(camera->angle.x);
    camera_direction.z = cosf(camera->angle.x) * sinf(camera->angle.y);
    depth = vector.x * camera_direction.x +
        vector.y * camera_direction.y +
        vector.z * camera_direction.z;
    return depth;
}
