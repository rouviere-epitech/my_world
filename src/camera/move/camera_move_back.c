/*
** EPITECH PROJECT, 2026
** camera_move_back.c
** File description:
** Function to move the camera back
*/
#include <SFML/Window/Event.h>
#include <math.h>
#include "camera/camera.h"
#include "main.h"

int camera_move_back(camera_t *camera, float delta_time)
{
    if (!sfKeyboard_isKeyPressed(sfKeyS))
        return SUCCESS;
    camera->pos.x += sinf(camera->angle.y) * camera->speed * delta_time;
    camera->pos.y -= cosf(camera->angle.y) * camera->speed * delta_time;
    camera->updated_this_frame = true;
    return SUCCESS;
}
