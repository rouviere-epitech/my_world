/*
** EPITECH PROJECT, 2026
** block_get_neighbor.c
** File description:
** Get block neighbor functions
*/
#include "world/block.h"
#include "world/world.h"

block_t *block_get_neighbor(world_t *world, block_t *block, face_type_t face)
{
    vector3i_t neighbor_pos = block->pos;

    switch (face) {
        case FACE_FRONT:
            neighbor_pos.y += 1;
            break;
        case FACE_BACK:
            neighbor_pos.y -= 1;
            break;
        case FACE_LEFT:
            neighbor_pos.x -= 1;
            break;
        case FACE_RIGHT:
            neighbor_pos.x += 1;
            break;
        case FACE_BOTTOM:
            neighbor_pos.z -= 1;
            break;
        case FACE_TOP:
            neighbor_pos.z += 1;
            break;
    }
    return world_get_block_at(world, &neighbor_pos);
}
