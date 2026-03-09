/*
** EPITECH PROJECT, 2026
** calculate_ray_next_step.c
** File description:
** Function to calculate the next step of a ray in raycasting
*/
#include <SFML/System/Vector3.h>
#include "vector3i.h"
#include "utils.h"

void calcualte_ray_next_step(vector3i_t *voxel,
    vector3i_t *step,
    sfVector3f *tMax,
    sfVector3f *tDelta)
{
    if (tMax->x < tMax->y && tMax->x < tMax->z) {
        tMax->x += tDelta->x;
        voxel->x += step->x;
    } else if (tMax->y < tMax->z) {
        tMax->y += tDelta->y;
        voxel->y += step->y;
    } else {
        tMax->z += tDelta->z;
        voxel->z += step->y;
    }
}