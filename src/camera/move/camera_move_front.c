/*
** EPITECH PROJECT, 2026
** camera_move_front.c
** File description:
** Function to move the camera front
*/
#include <math.h>
#include "camera/camera.h"
#include "main.h"

int camera_move_front(camera_t *camera, float delta_time)
{
    if (!sfKeyboard_isKeyPressed(sfKeyZ))
        return SUCCESS;
    camera->pos.x -= sinf(camera->angle.y) * camera->speed * delta_time;
    camera->pos.y += cosf(camera->angle.y) * camera->speed * delta_time;
    camera->updated_this_frame = true;
    return SUCCESS;
}
