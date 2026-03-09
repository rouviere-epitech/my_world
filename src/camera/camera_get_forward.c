/*
** EPITECH PROJECT, 2026
** camera_get_forward.c
** File description:
** Function to get the camera forward direction vector
*/
#include <SFML/System/Vector3.h>
#include <math.h>
#include "camera/camera.h"

sfVector3f camera_get_forward(camera_t *camera)
{
    sfVector3f dir;
    dir.x = cosf(camera->angle.x) * -sinf(camera->angle.y);
    dir.y = cosf(camera->angle.x) * cosf(camera->angle.y);
    dir.z = sinf(camera->angle.x);
    return dir;
}
