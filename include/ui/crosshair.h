/*
** EPITECH PROJECT, 2026
** crosshair.h
** File description:
** Crosshair UI element definition
*/
#ifndef CROSSHAIR_H
    #define CROSSHAIR_H
    #include <SFML/Graphics.h>
    #include <SFML/Graphics/Color.h>
    #include "game/contracts.h"

typedef struct crosshair_s {
    sfRectangleShape *horizontal;
    sfRectangleShape *vertical;
    int size;
    int thickness;
    sfColor color;
} crosshair_t;

void ui_crosshair_init(crosshair_t *crosshair);
void ui_crosshair_render(game_t *game, crosshair_t *crosshair);
void ui_crosshair_clean(crosshair_t *crosshair);

#endif // CROSSHAIR_H
