/*
** EPITECH PROJECT, 2026
** camera_move_front.c
** File description:
** Function to move the camera front
*/
#include <math.h>
#include "camera/camera.h"
#include "main.h"

int camera_move_front(camera_t *camera)
{
    if (sfKeyboard_isKeyPressed(sfKeyZ)) {
        camera->velocity.x = -sinf(camera->angle.y) * camera->speed;
        camera->velocity.y = cosf(camera->angle.y) * camera->speed;
        camera->updated_this_frame = true;
    }
    return SUCCESS;
}
