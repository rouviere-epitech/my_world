/*
** EPITECH PROJECT, 2026
** ui_crosshair_init.c
** File description:
** Function to initialize the crosshair UI element
*/
#include <SFML/Graphics.h>
#include "ui/crosshair.h"

void ui_crosshair_init(crosshair_t *crosshair)
{
    crosshair->size = 30;
    crosshair->thickness = 3;
    crosshair->color = sfColor_fromRGBA(255, 255, 255, 128);
    crosshair->horizontal = sfRectangleShape_create();
    crosshair->vertical = sfRectangleShape_create();
    if (!crosshair->horizontal || !crosshair->vertical)
        return;
    sfRectangleShape_setSize(crosshair->horizontal,
        (sfVector2f){crosshair->size, crosshair->thickness});
    sfRectangleShape_setFillColor(crosshair->horizontal, crosshair->color);
    sfRectangleShape_setSize(crosshair->vertical,
        (sfVector2f){crosshair->thickness, crosshair->size});
    sfRectangleShape_setFillColor(crosshair->vertical, crosshair->color);
}
