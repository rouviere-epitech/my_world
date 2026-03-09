/*
** EPITECH PROJECT, 2026
** renderer_init.c
** File description:
** Function to init the renderer
*/
#include <SFML/Graphics.h>
#include <SFML/Graphics/RenderWindow.h>
#include <stdlib.h>
#include "camera/camera.h"
#include "main.h"
#include "renderer/renderer.h"

static sfRenderWindow *create_window(void)
{
    sfVector2i center = {WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2};
    sfVideoMode mode = {WINDOW_WIDTH, WINDOW_HEIGHT, 64};
    sfRenderWindow *window =
        sfRenderWindow_create(mode, "MyWorld", sfResize | sfClose, NULL);

    sfRenderWindow_setFramerateLimit(window, 60);
    sfRenderWindow_setMouseCursorVisible(window, sfFalse);
    sfMouse_setPositionRenderWindow(center, window);
    return window;
}

int renderer_init(renderer_t *renderer, camera_t *camera)
{
    renderer->camera = camera;
    renderer->window = create_window();
    renderer->window_size = sfRenderWindow_getSize(renderer->window);
    if (!renderer->window)
        return ERROR;
    return SUCCESS;
}
