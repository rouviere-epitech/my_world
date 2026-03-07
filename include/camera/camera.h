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

typedef struct camera_s {
    sfVector2f pos;
    sfVector2f angle;
    float zoom;
} camera_t;

void camera_init(game_t *game, camera_t *camera);
void camera_register_events(game_t *game);
void camera_default_view(game_t *game, camera_t *camera);

void camera_register_move_down(game_t *game);
void camera_register_move_up(game_t *game);
void camera_register_move_left(game_t *game);
void camera_register_move_right(game_t *game);
void camera_register_zoom_in(game_t *game);
void camera_register_zoom_out(game_t *game);
void camera_register_reset_view(game_t *game);
void camera_register_rotate_left(game_t *game);
void camera_register_rotate_right(game_t *game);
void camera_register_rotate_up(game_t *game);
void camera_register_rotate_down(game_t *game);

#endif /* CAMERA_H */
