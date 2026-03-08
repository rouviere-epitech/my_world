/*
** EPITECH PROJECT, 2026
** sfVector3f_distance.c
** File description:
** Function to calculate the distance between two sfVector3f vectors
*/
#include <SFML/System/Vector3.h>
#include <math.h>
#include "utils.h"

float sfVector3f_distance(sfVector3f *a, sfVector3f *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}
