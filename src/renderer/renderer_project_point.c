/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** render_project_point
*/

#include <SFML/Graphics.h>
#include <math.h>
#include "camera/camera.h"
#include "renderer/renderer.h"

sfVector2f renderer_project_point(renderer_t *renderer, sfVector3f point)
{
    sfVector2f projected_point;
    float zoom = renderer->camera->zoom;

    projected_point.x = (cosf(renderer->camera->angle_x) * point.x -
                            cosf(renderer->camera->angle_x) * point.y) *
                            zoom +
                        renderer->camera->x;
    projected_point.y =
        (sinf(renderer->camera->angle_y) * point.y +
            sinf(renderer->camera->angle_y) * point.x - point.z) *
            zoom +
        renderer->camera->y;
    return projected_point;
}
