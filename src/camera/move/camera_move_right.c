/*
** EPITECH PROJECT, 2026
** camera_move_right.c
** File description:
** Function to move the camera right
*/
#include <math.h>
#include "camera/camera.h"
#include "main.h"

int camera_move_right(camera_t *camera)
{
    if (sfKeyboard_isKeyPressed(sfKeyD)) {
        camera->velocity.x += cosf(camera->angle.y) * camera->speed;
        camera->velocity.y += sinf(camera->angle.y) * camera->speed;
        camera->updated_this_frame = true;
    }
    return SUCCESS;
}
