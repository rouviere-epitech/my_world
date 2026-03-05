/*
** EPITECH PROJECT, 2026
** renderer.h
** File description:
** Renderer function and structure declarations
*/
#ifndef RENDERER_H
    #define RENDERER_H
    #include <SFML/Graphics.h>
    #include <camera/camera.h>

typedef struct renderer_s {
    sfRenderWindow *window;
    camera_t *camera;
} renderer_t;

int renderer_init(renderer_t *renderer, camera_t *camera);
void renderer_clean(renderer_t *renderer);

#endif /* RENDERER_H */
