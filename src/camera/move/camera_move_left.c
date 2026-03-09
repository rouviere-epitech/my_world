/*
** EPITECH PROJECT, 2026
** camera_move_left.c
** File description:
** Function to move the camera left
*/
#include <math.h>
#include "camera/camera.h"
#include "main.h"

int camera_move_left(camera_t *camera, float delta_time)
{
    if (!sfKeyboard_isKeyPressed(sfKeyQ))
        return SUCCESS;
    camera->pos.x -= cosf(camera->angle.y) * camera->speed * delta_time;
    camera->pos.y -= sinf(camera->angle.y) * camera->speed * delta_time;
    camera->updated_this_frame = true;
    return SUCCESS;
}
