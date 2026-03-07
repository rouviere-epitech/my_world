/*
** EPITECH PROJECT, 2026
** array.h
** File description:
** Dynamic array struct definition
*/

#ifndef ARRAY_H
    #define ARRAY_H
    #include <stddef.h>

typedef struct array_s {
    int count;
    int capacity;
    void **data;
} array_t;

int format_array_index(array_t *array, int index, int allow_overflow);

array_t *create_array(void);
int array_insert(array_t *array, int index, void *element);
int array_push(array_t *array, void *element);
int array_remove(array_t *array, int index);
void free_array(array_t *array);

#endif // ARRAY_H
