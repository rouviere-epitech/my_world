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
    #include "SFML/Graphics.h"

typedef struct camera_s {
    int x;
    int y;
    float angle_x;
    float angle_y;
    float zoom;
} camera_t;

void camera_init(game_t *game, camera_t *camera);

void camera_move_down(game_t *game, sfEvent *event);
void camera_move_up(game_t *game, sfEvent *event);
void camera_move_left(game_t *game, sfEvent *event);
void camera_move_right(game_t *game, sfEvent *event);
void camera_zoom_in(game_t *game, sfEvent *event);
void camera_zoom_out(game_t *game, sfEvent *event);
void camera_reset_view(game_t *game, sfEvent *event);

#endif /* CAMERA_H */
