/*
** EPITECH PROJECT, 2026
** camera_apply_physics.c
** File description:
** Function to apply physics to the camera, including gravity and collision
* handling
*/
#include "camera/camera.h"
#include "main.h"

static void apply_gravity(camera_t *camera, float delta_time)
{
    if (!camera->on_ground) {
        camera->velocity.z += GRAVITY * delta_time;
        if (camera->velocity.z < TERMINAL_VELOCITY)
            camera->velocity.z = TERMINAL_VELOCITY;
    } else {
        camera->velocity.z = 0.0f;
    }
}

static void handle_velociy(camera_t *camera, float delta_time)
{
    sfVector3f new_pos = camera->pos;

    new_pos.x += camera->velocity.x * delta_time;
    new_pos.y += camera->velocity.y * delta_time;
    new_pos.z += camera->velocity.z * delta_time;
    camera_handle_collisions(camera, &new_pos, delta_time);
}

int camera_apply_physics(camera_t *camera, float delta_time)
{
    apply_gravity(camera, delta_time);
    handle_velociy(camera, delta_time);
    return SUCCESS;
}
