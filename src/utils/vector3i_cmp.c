/*
** EPITECH PROJECT, 2026
** vector3i_cmp.c
** File description:
** Function to compare two vector3i_t vectors
*/
#include "utils.h"
#include "vector3i.h"

bool vector3i_cmp(vector3i_t a, vector3i_t b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}
