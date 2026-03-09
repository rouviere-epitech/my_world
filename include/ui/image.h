/*
** EPITECH PROJECT, 2026
** ui/image.h
** File description:
** UI image element definition and related functions
*/
#ifndef UI_IMAGE_H
    #define UI_IMAGE_H
    #include <SFML/Graphics.h>
    #include "game/contracts.h"

typedef struct ui_image_s {
    sfTexture *texture;
    sfSprite *sprite;
    sfVector2f pos;
    sfVector2f scale;
} ui_image_t;

ui_image_t *ui_image_create(const char *path, const sfVector2f *pos,
    const sfVector2f *scale);
void ui_image_render(game_t *game, ui_image_t *image);
void ui_image_destroy(ui_image_t *image);

#endif // UI_IMAGE_H
