/*
** EPITECH PROJECT, 2026
** ui/toolbar.h
** File description:
** Toolbar UI element definition and related functions
*/

#ifndef TOOLBAR_H
    #define TOOLBAR_H
    #include <SFML/Graphics.h>
    #include "registry/item.h"
    #include "ui/contracts.h"
    #include "game/contracts.h"

typedef struct iso_metrics_s {
    float cx;
    float icon_top;
    float sw;
    float th;
    float sh;
} iso_metrics_t;

typedef struct toolbar_s {
    item_t *slots[9];
    int selected;
    sfText *text;
} toolbar_t;

void ui_toolbar_init(game_t *game, ui_t *ui);
void ui_toolbar_render(game_t *game);
void ui_toolbar_render_item(sfRenderWindow *window,
    item_t *item,
    const sfVector2f *pos,
    const sfVector2f *size);
void ui_toolbar_register_move(game_t *game);
void ui_hand_render(game_t *game);

#endif // TOOLBAR_H
