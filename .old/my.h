/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#ifndef MY
    #define MY

    #define SUCCESS 0
    #define ERROR 84
    #define MAP_X 6
    #define MAP_Y 6
    #define SCALE 64
    #define OFFSET_X 960
    #define OFFSET_Y 300
    #define Z_SCALE 15
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>
    #include <SFML/Graphics.h>
    #include <math.h>

int my_isneg(int n);
int my_put_nbr(int nb);
int my_putchar(char c);
int my_putstr(char const *str);
int my_show_word_array(char *const *tab);
int my_str_to_int(char *str);
char *my_strcat(char *dest, char const *src);
int my_strcmp(char *s1, char *s2);
char *my_strcpy(char *dest, char const *src);
char *my_strdup(char *str);
int my_strlen(char const *str);
char *my_strncpy(char *dest, char const *src, int n);
void my_swap(int *a, int *b);

int display_usage(void);
int display_error(void);
int game_screen(void);
sfVector2f project_iso_point(int x, int y, int z);
sfVector2f **create_map(int **old_map);
int print_map(sfVector2f **new_map);
void free_int(int **map);
void free_vector(sfVector2f **map);
int draw_map(sfRenderWindow *window, sfVector2f **map);
sfVertexArray *create_line(sfVector2f *point1, sfVector2f *point2);
void handle_event(sfRenderWindow *window, sfEvent event);
sfVector2f **map_test(void);

#endif /* MY */
