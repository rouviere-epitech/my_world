/*
** EPITECH PROJECT, 2026
** get_ray_tDelta.c
** File description:
** Function to calculate the tDelta for raycasting
*/
#include <SFML/System/Vector3.h>
#include <math.h>
#include "utils.h"

sfVector3f get_ray_tDelta(sfVector3f *direction)
{
    sfVector3f tDelta;

    tDelta.x = BLOCK_SIZE / fabs(direction->x);
    tDelta.y = BLOCK_SIZE / fabs(direction->y);
    tDelta.z = BLOCK_SIZE / fabs(direction->z);
    return tDelta;
}
