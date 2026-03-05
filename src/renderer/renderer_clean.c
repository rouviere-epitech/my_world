/*
** EPITECH PROJECT, 2026
** renderer_clean.c
** File description:
** Function to clean the renderer
*/
#include <SFML/Graphics.h>
#include "renderer/renderer.h"

void renderer_clean(renderer_t *renderer)
{
    if (!renderer)
        return;
    if (renderer->window)
        sfRenderWindow_destroy(renderer->window);
}
