/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** ui
*/

#ifndef UI_H
    #define UI_H

    #include <SFML/Graphics.h>
    #include "utils.h"
    #include "world/block.h"
    #include "camera/camera.h"
    #include "game/game.h"

typedef struct ui_element_s {
    sfVector2f pos;
    sfVector2f size;
    char *text;
    void (*on_click)(void *);
} ui_element_t;

typedef struct ui_image_s {
    sfTexture *texture;
    sfSprite *sprite;
    sfVector2f pos;
    sfVector2f scale;
} ui_image_t;

ui_element_t *ui_create_place_button(void);
void ui_render(game_t *game, ui_element_t *element);
void ui_render_image(game_t *game, ui_image_t *image);
ui_image_t *ui_image_create(const char *path, const sfVector2f *pos,
    const sfVector2f *scale);

void ui_image_destroy(ui_image_t *image);

#endif // UI_H
