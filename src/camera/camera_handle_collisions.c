/*
** EPITECH PROJECT, 2026
** camera_handle_collisions.c
** File description:
** Function to handle camera collisions with the world
*/
#include <math.h>
#include "camera/camera.h"
#include "vector3i.h"
#include "world/world.h"

static void
get_hitbox_points(camera_t *camera, sfVector3f pos, sfVector3f points[10])
{
    float half_width = camera->hitbox_size.x / 2.0f;
    float half_depth = camera->hitbox_size.y / 2.0f;
    float height = camera->hitbox_size.z;

    points[0] = (sfVector3f){pos.x - half_width,
        pos.y - half_depth,
        pos.z - height + 0.1f};
    points[1] = (sfVector3f){pos.x + half_width,
        pos.y - half_depth,
        pos.z - height + 0.1f};
    points[2] = (sfVector3f){pos.x - half_width,
        pos.y + half_depth,
        pos.z - height + 0.1f};
    points[3] = (sfVector3f){pos.x + half_width,
        pos.y + half_depth,
        pos.z - height + 0.1f};
    points[4] =
        (sfVector3f){pos.x - half_width, pos.y - half_depth, pos.z + 0.1f};
    points[5] =
        (sfVector3f){pos.x + half_width, pos.y - half_depth, pos.z + 0.1f};
    points[6] =
        (sfVector3f){pos.x - half_width, pos.y + half_depth, pos.z + 0.1f};
    points[7] =
        (sfVector3f){pos.x + half_width, pos.y + half_depth, pos.z + 0.1f};
    points[8] = (sfVector3f){pos.x - half_width,
        pos.y - half_depth,
        pos.z - height / 2 + 0.1f};
    points[9] = (sfVector3f){pos.x + half_width,
        pos.y + half_depth,
        pos.z - height / 2 + 0.1f};
}

static bool check_collision(camera_t *camera, sfVector3f pos)
{
    sfVector3f points[10];
    vector3i_t block_pos = {0, 0, 0};

    get_hitbox_points(camera, pos, points);
    for (int i = 0; i < 10; i++) {
        block_pos.x = (int)floorf(points[i].x);
        block_pos.y = (int)floorf(points[i].y);
        block_pos.z = (int)floorf(points[i].z);
        if (world_get_block_at(camera->world, &block_pos))
            return true;
    }
    return false;
}

void camera_handle_collisions(camera_t *camera,
    sfVector3f *new_pos,
    float delta_time)
{
    sfVector3f temp_pos = camera->pos;

    (void)delta_time;
    temp_pos.x = new_pos->x;
    if (check_collision(camera, temp_pos)) {
        temp_pos.x = camera->pos.x;
        camera->velocity.x = 0.0f;
    }
    temp_pos.y = new_pos->y;
    if (check_collision(camera, temp_pos)) {
        temp_pos.y = camera->pos.y;
        camera->velocity.y = 0.0f;
    }
    temp_pos.z = new_pos->z;
    if (check_collision(camera, temp_pos)) {
        if (camera->velocity.z < 0) {
            camera->on_ground = true;
            temp_pos.z = floorf(camera->pos.z) + 1.0f;
        } else {
            temp_pos.z = camera->pos.z;
        }
        camera->velocity.z = 0.0f;
    } else {
        sfVector3f ground_check = temp_pos;
        ground_check.z -= 0.1f;
        camera->on_ground = check_collision(camera, ground_check);
    }
    camera->pos = temp_pos;
    camera->updated_this_frame = true;
}
