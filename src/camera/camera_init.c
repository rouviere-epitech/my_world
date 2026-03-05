/*
** EPITECH PROJECT, 2026
** camera_init.c
** File description:
** Function to init the camera
*/
#include "camera/camera.h"

void camera_init(camera_t *camera)
{
    camera->x = DEFAULT_CAMERA_X;
    camera->y = DEFAULT_CAMERA_Y;
    camera->angle_x = DEFAULT_CAMERA_ANGLE_X;
    camera->angle_y = DEFAULT_CAMERA_ANGLE_Y;
    camera->zoom = DEFAULT_CAMERA_ZOOM;
}
