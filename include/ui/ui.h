/*
** EPITECH PROJECT, 2026
** ui/ui.h
** File description:
** UI structure definition and related function declarations
*/
#ifndef UI_H
    #define UI_H
    #include <SFML/Graphics.h>
    #include "ui/crosshair.h"
    #include "ui/toolbar.h"
    #include "game/contracts.h"

typedef struct ui_s {
    toolbar_t toolbar;
    crosshair_t crosshair;
    ui_image_t *hand;
    sfFont *font;
} ui_t;

int ui_init(game_t *game, ui_t *ui);
void ui_render(game_t *game, ui_t *ui);
void ui_clean(ui_t *ui);

#endif // UI_H
