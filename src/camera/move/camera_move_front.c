/*
** EPITECH PROJECT, 2026
** camera_move_front.c
** File description:
** Function to move the camera front
*/
#include "camera/camera.h"
#include "main.h"

int camera_move_front(camera_t *camera, float delta_time)
{
    sfVector3f forward;

    camera_get_forward(camera, &forward);
    if (!sfKeyboard_isKeyPressed(sfKeyZ))
        return SUCCESS;
    camera->pos.x += forward.x * camera->speed * delta_time;
    camera->pos.y += forward.y * camera->speed * delta_time;
    camera->updated_this_frame = true;
    return SUCCESS;
}
