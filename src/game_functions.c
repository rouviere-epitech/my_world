/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
*/

#include "my.h"

static void handle_event(sfRenderWindow *window, sfEvent event)
{
    if (event.type == sfEvtClosed)
        sfRenderWindow_close(window);
    if (event.type == sfEvtKeyPressed && event.key.code == sfKeyEscape)
        sfRenderWindow_close(window);
}

static void free_int(int **map)
{
    if (!map)
        return;
    for (int i = 0; i < MAP_Y; i++)
        free(map[i]);
    free(map);
}

static void free_vector(sfVector2f **map)
{
    if (!map)
        return;
    for (int i = 0; i < MAP_Y; i++)
        free(map[i]);
    free(map);
}

static sfVector2f **map_test(void)
{
    int map[MAP_Y][MAP_X] = {
        {00, 00, 00, 00, 00, 00},
        {00, 00, 00, 00, 00, 00},
        {00, 00, 00, 05, 03, 00},
        {00, 00, 00, 00, 00, 00},
        {00, 00, 00, 00, 00, 00},
        {00, 00, 00, 00, 00, 00},
    };
    int **old_map = malloc(sizeof(int *) * MAP_Y);
    sfVector2f **new_map = NULL;

    for (int i = 0; i < MAP_Y; i++) {
        old_map[i] = malloc(sizeof(int) * MAP_X);
        for (int j = 0; j < MAP_X; j++)
            old_map[i][j] = map[i][j];
    }
    new_map = create_map(old_map);
    free_int(old_map);
    return new_map;
}

sfVertexArray *create_line(sfVector2f *point1, sfVector2f *point2)
{
    sfVertexArray *vertex_array = sfVertexArray_create();
    sfVertex vertex1 = {.position = *point1, .color = sfWhite};
    sfVertex vertex2 = {.position = *point2, .color = sfWhite};

    sfVertexArray_append(vertex_array, vertex1);
    sfVertexArray_append(vertex_array, vertex2);
    sfVertexArray_setPrimitiveType(vertex_array, sfLinesStrip);
    return vertex_array;
}

static void check_draw(sfRenderWindow *window, sfVector2f **map, int x, int y)
{
    sfVertexArray *line = NULL;

    if (x + 1 < MAP_X) {
        line = create_line(&map[y][x], &map[y][x + 1]);
        sfRenderWindow_drawVertexArray(window, line, NULL);
        sfVertexArray_destroy(line);
    }
    if (y + 1 < MAP_Y) {
        line = create_line(&map[y][x], &map[y + 1][x]);
        sfRenderWindow_drawVertexArray(window, line, NULL);
        sfVertexArray_destroy(line);
    }
}

static int draw_2d_map(sfRenderWindow *window, sfVector2f **map)
{
    for (int y = 0; y < MAP_Y; y++)
        for (int x = 0; x < MAP_X; x++)
            check_draw(window, map, x, y);
    return 0;
}

static void game(sfRenderWindow *window)
{
    sfEvent event;
    sfVector2f **map = map_test();

    while (sfRenderWindow_isOpen(window)) {
        while (sfRenderWindow_pollEvent(window, &event))
            handle_event(window, event);
        sfRenderWindow_clear(window, sfBlack);
        draw_2d_map(window, map);
        sfRenderWindow_display(window);
    }
    free_vector(map);
}

int game_screen(void)
{
    sfVideoMode mode = {1920, 1080, 32};
    sfRenderWindow *window = sfRenderWindow_create(mode, "my_world",
        sfResize | sfClose, NULL);

    game(window);
    sfRenderWindow_destroy(window);
    return 0;
}
