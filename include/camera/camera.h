/*
** EPITECH PROJECT, 2026
** camera.h
** File description:
** Camera declarations
*/

#ifndef CAMERA_H
    #define CAMERA_H
    #include "game/contracts.h"
    #include "world/contracts.h"
    #include <SFML/Graphics.h>
    #include <stdbool.h>
    #define GRAVITY -35.0f
    #define TERMINAL_VELOCITY -50.0f

typedef struct camera_s {
    sfVector3f pos;
    sfVector3f angle;
    sfVector2i pos_screen;
    float zoom;
    float sensitivity;
    float speed;
    sfVector3f hitbox_size;
    bool on_ground;
    sfVector3f velocity;
    bool updated_this_frame;
    world_t *world;
    float jump_velocity;
} camera_t;

void camera_init(game_t *game, camera_t *camera);
void camera_update(game_t *game);
void camera_register_events(game_t *game);
void camera_default_view(game_t *game, camera_t *camera);
void camera_get_forward(camera_t *camera, sfVector3f *out);

void camera_register_reset_view(game_t *game);

int camera_jump(camera_t *camera);
int camera_move_front(camera_t *camera);
int camera_move_back(camera_t *camera);
int camera_move_left(camera_t *camera);
int camera_move_right(camera_t *camera);

int camera_apply_physics(camera_t *camera, float delta_time);
void camera_handle_collisions(camera_t *camera,
    sfVector3f *new_pos, float delta_time);

#endif /* CAMERA_H */
