/*
** EPITECH PROJECT, 2026
** vector3i_distance.c
** File description:
** Function to calculate the distance between two vector3i vectors
*/
#include <SFML/System/Vector3.h>
#include <math.h>
#include "utils.h"
#include "vector3i.h"

float vector3i_distance(vector3i_t *a, vector3i_t *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}
