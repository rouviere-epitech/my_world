/*
** EPITECH PROJECT, 2026
** camera_move_up.c
** File description:
** Function to move the camera up
*/
#include "camera/camera.h"
#include "main.h"

int camera_move_up(camera_t *camera, float delta_time)
{
    if (!sfKeyboard_isKeyPressed(sfKeySpace))
        return SUCCESS;
    camera->pos.z += camera->speed * delta_time;
    camera->updated_this_frame = true;
    return SUCCESS;
}
