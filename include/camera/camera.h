/*
** EPITECH PROJECT, 2026
** camera.h
** File description:
** Camera declarations
*/

#ifndef CAMERA_H
    #define CAMERA_H
    #define DEFAULT_CAMERA_X 0
    #define DEFAULT_CAMERA_Y 0
    #define DEFAULT_CAMERA_ZOOM 1.0f
    #define DEFAULT_CAMERA_ANGLE_X 0.785398f
    #define DEFAULT_CAMERA_ANGLE_Y 0.610865f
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

void camera_register_move_down(game_t *game);
void camera_register_move_up(game_t *game);
void camera_register_move_front(game_t *game);
void camera_register_move_back(game_t *game);
void camera_register_move_left(game_t *game);
void camera_register_move_right(game_t *game);

void camera_register_zoom(game_t *game);
void camera_register_reset_view(game_t *game);

#endif /* CAMERA_H */
