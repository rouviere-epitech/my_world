/*
** EPITECH PROJECT, 2026
** create_array.c
** File description:
** Create a dynamic array
*/
#include <stdlib.h>
#include "array.h"

array_t *create_array(void)
{
    array_t *array = malloc(sizeof(array_t));

    if (array == NULL)
        return NULL;
    array->count = 0;
    array->capacity = 4;
    array->data = malloc(sizeof(void *) * array->capacity);
    if (array->data == NULL) {
        free(array);
        return NULL;
    }
    for (int i = 0; i < array->capacity; i++)
        array->data[i] = NULL;
    return array;
}
