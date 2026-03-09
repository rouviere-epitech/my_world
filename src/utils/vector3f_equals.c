/*
** EPITECH PROJECT, 2026
** vector3f_equals.c
** File description:
** Function to compare two sfVector3f
*/
#include <SFML/System/Vector3.h>
#include <stdbool.h>
#include "utils.h"

bool vector3f_equals(const sfVector3f *a, const sfVector3f *b)
{
    return a->x == b->x && a->y == b->y && a->z == b->z;
}
