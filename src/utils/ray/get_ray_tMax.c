/*
** EPITECH PROJECT, 2026
** get_ray_tMax.c
** File description:
** Function to calculate the tMax for raycasting
*/
#include <SFML/System/Vector3.h>
#include "utils.h"
#include "vector3i.h"

static sfVector3f get_next_boundary(vector3i_t *voxel, vector3i_t *step)
{
    sfVector3f next;

    next.x =
        (step->x > 0) ? (voxel->x + 1) * BLOCK_SIZE : voxel->x * BLOCK_SIZE;
    next.y =
        (step->y > 0) ? (voxel->y + 1) * BLOCK_SIZE : voxel->y * BLOCK_SIZE;
    next.z =
        (step->z > 0) ? (voxel->z + 1) * BLOCK_SIZE : voxel->z * BLOCK_SIZE;
    return next;
}

sfVector3f
get_ray_tMax(sfVector3f *origin, sfVector3f *direction, vector3i_t *step)
{
    sfVector3f tMax;
    vector3i_t voxel = get_block_pos(origin);
    sfVector3f next_boundary = get_next_boundary(&voxel, step);

    tMax.x = (next_boundary.x - origin->x) / direction->x;
    tMax.y = (next_boundary.y - origin->y) / direction->y;
    tMax.z = (next_boundary.z - origin->z) / direction->z;
    return tMax;
}
