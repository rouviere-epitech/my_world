/*
** EPITECH PROJECT, 2026
** free_array.c
** File description:
** Free a dynamic array and all its elements
*/
#include <stdlib.h>
#include "array.h"

void free_array(array_t *array)
{
    if (array == NULL)
        return;
    free(array->data);
    free(array);
}
