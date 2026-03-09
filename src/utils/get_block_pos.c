/*
** EPITECH PROJECT, 2026
** get_block_pos.c
** File description:
** Function to get the block position from a world position
*/
#include <SFML/System/Vector3.h>
#include "utils.h"
#include "vector3i.h"
#include "world/block.h"

vector3i_t get_block_pos(sfVector3f *vector)
{
    vector3i_t block_pos;

    block_pos.x = vector->x / BLOCK_SIZE;
    block_pos.y = vector->y / BLOCK_SIZE;
    block_pos.z = vector->z / BLOCK_SIZE;
    return block_pos;
}
