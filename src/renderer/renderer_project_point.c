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

static sfVector3f rotate_yaw_pitch(const sfVector3f *v,
    const sfVector3f *angles)
{
    sfVector3f initial = *v;
    sfVector3f result;
    float cos_y = cosf(angles->y);
    float sin_y = sinf(angles->y);
    float x1 = cos_y * initial.x + sin_y * initial.y;
    float y1 = -sin_y * initial.x + cos_y * initial.y;
    float cos_x = cosf(angles->x);
    float sin_x = sinf(angles->x);
    float z2 = cos_x * initial.z - sin_x * y1;
    float y2 = sin_x * initial.z + cos_x * y1;

    result.x = x1;
    result.y = y2;
    result.z = z2;
    return result;
}

static sfVector2f perspective_project(const sfVector3f *v,
    float zoom,
    const sfVector2i *screen_center)
{
    sfVector2f p;
    float depth = (v->y != 0) ? v->y : 0.0001f;

    p.x = (v->x / depth) * zoom + screen_center->x;
    p.y = -(v->z / depth) * zoom + screen_center->y;
    return p;
}

sfVector2f renderer_project_point(renderer_t *renderer, const sfVector3f *point)
{
    sfVector3f relative;
    sfVector3f rotated;
    float zoom = renderer->camera->zoom;

    relative.x = point->x - renderer->camera->pos.x;
    relative.y = point->y - renderer->camera->pos.y;
    relative.z = point->z - renderer->camera->pos.z;
    rotated = rotate_yaw_pitch(&relative, &renderer->camera->angle);
    return perspective_project(&rotated, zoom, &renderer->camera->pos_screen);
}
