/*
** EPITECH PROJECT, 2026
** camera_get_forward.c
** File description:
** Function to get the camera forward direction vector
*/
#include <SFML/System/Vector3.h>
#include <math.h>
#include "camera/camera.h"

void camera_get_forward(camera_t *camera, sfVector3f *out)
{
    out->x = cosf(camera->angle.x) * -sinf(camera->angle.y);
    out->y = cosf(camera->angle.x) * cosf(camera->angle.y);
    out->z = sinf(camera->angle.x);
}
