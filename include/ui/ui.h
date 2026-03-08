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

ui_element_t *ui_create_place_button(void);
void ui_render(game_t *game, ui_element_t *element);

#endif // UI_H
