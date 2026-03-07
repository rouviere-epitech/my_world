/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** render_project_point
*/

#include <SFML/Graphics.h>
#include "renderer/renderer.h"
#include "camera/camera.h"
#include <math.h>

sfVector2f renderer_project_point(renderer_t *renderer, int x, int y, int z)
{
    sfVector2f point;

    point.x = cosf(renderer->camera->angle_x) * x -
        cosf(renderer->camera->angle_x) * y;
    point.y = sinf(renderer->camera->angle_y) * y +
        sinf(renderer->camera->angle_y) * x - z;
    return point;
}
