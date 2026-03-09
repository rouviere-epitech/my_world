/*
** EPITECH PROJECT, 2026
** renderer_camera_move_down.c
** File description:
** Function to move the camera down
*/
#include <SFML/Window/Keyboard.h>
#include "camera/camera.h"
#include "main.h"

int camera_move_down(camera_t *camera, float delta_time)
{
    if (!sfKeyboard_isKeyPressed(sfKeyLControl))
        return SUCCESS;
    camera->pos.z -= camera->speed * delta_time;
    camera->updated_this_frame = true;
    return SUCCESS;
}
