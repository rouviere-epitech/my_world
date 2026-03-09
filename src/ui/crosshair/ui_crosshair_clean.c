/*
** EPITECH PROJECT, 2026
** ui_crosshair_clean.c
** File description:
** Function to clean up crosshair resources
*/
#include <SFML/Graphics.h>
#include "ui/crosshair.h"

void ui_crosshair_clean(crosshair_t *crosshair)
{
    sfRectangleShape_destroy(crosshair->horizontal);
    sfRectangleShape_destroy(crosshair->vertical);
}
