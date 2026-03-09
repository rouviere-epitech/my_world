/*
** EPITECH PROJECT, 2026
** renderer_is_point_visible.c
** File description:
** Function to check if a point is in the camera's view
*/
#include <SFML/Graphics.h>
#include <stdbool.h>
#include "camera/camera.h"
#include "renderer/renderer.h"
#include "utils.h"

bool renderer_is_point_visible(renderer_t *renderer, const sfVector3f *point)
{
    float zoom = renderer->camera->zoom;
    camera_t *camera = renderer->camera;
    sfVector3f relative;
    sfVector3f rotated;
    float px = 0.0f;
    float pz = 0.0f;
    float margin = 0.1f;

    relative.x = point->x - camera->pos.x;
    relative.y = point->y - camera->pos.y;
    relative.z = point->z - camera->pos.z;
    rotate_yaw_pitch(&relative, &camera->angle, &rotated);
    if (rotated.y <= -margin)
        return false;
    px = (rotated.x / rotated.y) * zoom + camera->pos_screen.x;
    pz = -(rotated.z / rotated.y) * zoom + camera->pos_screen.y;
    if (px < -margin || px > camera->pos_screen.x * 2 + margin)
        return false;
    return pz >= -margin && pz <= camera->pos_screen.y * 2 + margin;
}
