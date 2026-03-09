/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** block_calculate_depth
*/
#include "SFML/System/Vector3.h"
#include "camera/camera.h"
#include "world/block.h"

float block_calculate_depth(block_t *block, camera_t *camera)
{
    sfVector3f forward;
    float dx = 0.0f;
    float dy = 0.0f;
    float dz = 0.0f;

    camera_get_forward(camera, &forward);
    dx = (block->pos.x + 0.5f) - camera->pos.x;
    dy = (block->pos.y + 0.5f) - camera->pos.y;
    dz = (block->pos.z + 0.5f) - camera->pos.z;
    return dx * forward.x + dy * forward.y + dz * forward.z;
}
