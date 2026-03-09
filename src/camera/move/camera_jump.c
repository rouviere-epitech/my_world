/*
** EPITECH PROJECT, 2026
** camera_jump.c
** File description:
** Function to make the camera jump when the space key is pressed
*/
#include "camera/camera.h"
#include "main.h"

int camera_jump(camera_t *camera)
{
    if (camera->on_ground && sfKeyboard_isKeyPressed(sfKeySpace)) {
        camera->velocity.z = camera->jump_velocity;
        camera->on_ground = false;
        camera->updated_this_frame = true;
    }
    return SUCCESS;
}
