/*
** EPITECH PROJECT, 2026
** add_vectors.c
** File description:
** Function to add two 3D vectors together
*/
#include <SFML/System/Vector3.h>
#include "utils.h"

sfVector3f add_vectors(const sfVector3f *a, const sfVector3f *b)
{
    sfVector3f result;

    result.x = a->x + b->x;
    result.y = a->y + b->y;
    result.z = a->z + b->z;
    return result;
}
