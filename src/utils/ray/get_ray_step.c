/*
** EPITECH PROJECT, 2026
** get_ray_step.c
** File description:
** Function to calculate the step for raycasting
*/
#include <SFML/System/Vector3.h>
#include "vector3i.h"
#include "utils.h"

vector3i_t get_ray_step(sfVector3f *direction)
{
    vector3i_t step;

    step.x = (direction->x > 0) ? 1 : -1;
    step.y = (direction->y > 0) ? 1 : -1;
    step.z = (direction->z > 0) ? 1 : -1;
    return step;
}
