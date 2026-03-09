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

int camera_move_back(camera_t *camera)
{
    if (sfKeyboard_isKeyPressed(sfKeyS)) {
        camera->velocity.x += sinf(camera->angle.y) * camera->speed;
        camera->velocity.y -= cosf(camera->angle.y) * camera->speed;
        camera->updated_this_frame = true;
    }
    return SUCCESS;
}
