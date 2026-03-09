/*
** EPITECH PROJECT, 2026
** block_get_neighbor.c
** File description:
** Get block neighbor functions
*/
#include "world/block.h"
#include "world/world.h"

static void block_apply_horizontal_offset(vector3i_t *neighbor_pos,
    face_type_t face)
{
    switch (face) {
        case FACE_FRONT:
            neighbor_pos->y -= 1;
            break;
        case FACE_BACK:
            neighbor_pos->y += 1;
            break;
        case FACE_LEFT:
            neighbor_pos->x -= 1;
            break;
        case FACE_RIGHT:
            neighbor_pos->x += 1;
            break;
        default:
            break;
    }
}

static void block_apply_vertical_offset(vector3i_t *neighbor_pos,
    face_type_t face)
{
    switch (face) {
        case FACE_BOTTOM:
            neighbor_pos->z -= 1;
            break;
        case FACE_TOP:
            neighbor_pos->z += 1;
            break;
        default:
            break;
    }
}

void block_get_neighbor_pos(block_t *block, face_type_t face, vector3i_t *out)
{
    *out = block->pos;
    block_apply_horizontal_offset(out, face);
    block_apply_vertical_offset(out, face);
}

block_t *block_get_neighbor(block_t *block, face_type_t face)
{
    vector3i_t neighbor_pos;

    block_get_neighbor_pos(block, face, &neighbor_pos);
    return world_get_block_at(block->world, &neighbor_pos);
}
