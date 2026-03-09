/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** chunk_calculate_depth
*/
#include "SFML/System/Vector3.h"
#include "camera/camera.h"
#include "world/chunk.h"

float chunk_calculate_depth(chunk_t *chunk, camera_t *camera)
{
    sfVector3f forward;
    float dx = 0.0f;
    float dy = 0.0f;

    camera_get_forward(camera, &forward);
    dx = (chunk->pos.x + (CHUNK_SIZE / 2.0f)) - camera->pos.x;
    dy = (chunk->pos.y + (CHUNK_SIZE / 2.0f)) - camera->pos.y;
    return dx * forward.x + dy * forward.y;
}
