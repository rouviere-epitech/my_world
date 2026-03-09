/*
** EPITECH PROJECT, 2026
** camera_move_right.c
** File description:
** Function to move the camera right
*/
#include <math.h>
#include "camera/camera.h"
#include "main.h"

int camera_move_right(camera_t *camera, float delta_time)
{
    if (!sfKeyboard_isKeyPressed(sfKeyD))
        return SUCCESS;
    camera->pos.x += cosf(camera->angle.y) * camera->speed * delta_time;
    camera->pos.y += sinf(camera->angle.y) * camera->speed * delta_time;
    camera->updated_this_frame = true;
    return SUCCESS;
}
