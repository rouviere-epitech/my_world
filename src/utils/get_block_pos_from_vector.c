/*
** EPITECH PROJECT, 2026
** get_block_pos_from_vector.c
** File description:
** Function to convert a 3D vector position to block coordinates by flooring the values
*/
#include <SFML/System/Vector3.h>
#include <math.h>
#include "vector3i.h"
#include "utils.h"

vector3i_t get_block_pos_from_vector(sfVector3f *vector)
{
    vector3i_t block_pos;

    block_pos.x = (int)floorf(vector->x);
    block_pos.y = (int)floorf(vector->y);
    block_pos.z = (int)floorf(vector->z);
    return block_pos;
}