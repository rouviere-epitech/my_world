/*
** EPITECH PROJECT, 2026
** block_face_get_opposite.c
** File description:
** Function to get the opposite face type
*/
#include "world/block.h"

face_type_t block_face_get_opposite(face_type_t type)
{
    switch (type) {
        case FACE_FRONT:
            return FACE_BACK;
        case FACE_BACK:
            return FACE_FRONT;
        case FACE_LEFT:
            return FACE_RIGHT;
        case FACE_RIGHT:
            return FACE_LEFT;
        case FACE_BOTTOM:
            return FACE_TOP;
        case FACE_TOP:
            return FACE_BOTTOM;
    }
}
