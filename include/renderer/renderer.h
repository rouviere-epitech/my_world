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
    #include <stdbool.h>
    #define WINDOW_WIDTH 1920
    #define WINDOW_HEIGHT 1080

typedef struct renderer_s {
    sfRenderWindow *window;
    sfVector2u window_size;
    camera_t *camera;
} renderer_t;

int renderer_init(renderer_t *renderer, camera_t *camera);
void renderer_project_point(renderer_t *renderer, const sfVector3f *point,
    sfVector2f *out);
bool renderer_is_point_visible(renderer_t *renderer, const sfVector3f *point);
void renderer_clean(renderer_t *renderer);

#endif /* RENDERER_H */
