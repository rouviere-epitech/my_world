/*
** EPITECH PROJECT, 2026
** camera.h
** File description:
** Camera declarations
*/

#ifndef CAMERA_H
    #define CAMERA_H
    #include "game/contracts.h"
    #include <SFML/Graphics.h>
    #include <stdbool.h>

typedef struct camera_s {
    sfVector3f pos;
    sfVector3f angle;
    sfVector2i pos_screen;
    float zoom;
    float sensitivity;
    float speed;
    bool updated_this_frame;
} camera_t;

void camera_init(game_t *game, camera_t *camera);
void camera_update(game_t *game);
void camera_register_events(game_t *game);
void camera_default_view(game_t *game, camera_t *camera);
void camera_get_forward(camera_t *camera, sfVector3f *out);

void camera_register_reset_view(game_t *game);

int camera_move_down(camera_t *camera, float delta_time);
int camera_move_up(camera_t *camera, float delta_time);
int camera_move_front(camera_t *camera, float delta_time);
int camera_move_back(camera_t *camera, float delta_time);
int camera_move_left(camera_t *camera, float delta_time);
int camera_move_right(camera_t *camera, float delta_time);

#endif /* CAMERA_H */
