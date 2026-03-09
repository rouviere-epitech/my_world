/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** render_project_point
*/
#include <SFML/Graphics.h>
#include "camera/camera.h"
#include "renderer/renderer.h"
#include "utils.h"

static void perspective_project(const sfVector3f *v,
    float zoom,
    const sfVector2i *screen_center,
    sfVector2f *p)
{
    float depth = (v->y != 0) ? v->y : 0.0001f;

    p->x = (v->x / depth) * zoom + screen_center->x;
    p->y = -(v->z / depth) * zoom + screen_center->y;
}

void renderer_project_point(renderer_t *renderer, const sfVector3f *point,
    sfVector2f *out)
{
    sfVector3f relative;
    sfVector3f rotated;
    float zoom = renderer->camera->zoom;
    const float NEAR_CLIP = 0.1f;

    relative.x = point->x - renderer->camera->pos.x;
    relative.y = point->y - renderer->camera->pos.y;
    relative.z = point->z - renderer->camera->pos.z;
    rotate_yaw_pitch(&relative, &renderer->camera->angle, &rotated);
    if (rotated.y < NEAR_CLIP) {
        rotated.y = NEAR_CLIP;
    }
    perspective_project(&rotated, zoom, &renderer->camera->pos_screen, out);
}