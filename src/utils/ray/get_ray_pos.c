/*
** EPITECH PROJECT, 2026
** get_ray_pos.c
** File description:
** Function to calculate the position of a ray at a given t value
*/
#include <SFML/System/Vector3.h>
#include "utils.h"

sfVector3f get_ray_pos(sfVector3f *origin, sfVector3f *direction, float t)
{
    sfVector3f ray_pos;

    ray_pos.x = origin->x + direction->x * t;
    ray_pos.y = origin->y + direction->y * t;
    ray_pos.z = origin->z + direction->z * t;
    return ray_pos;
}
