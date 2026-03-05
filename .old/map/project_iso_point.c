/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** project_iso_point
*/

#include "my.h"

sfVector2f project_iso_point(int x, int y, int z)
{
    float angle_x = 0.785398f;
    float angle_y = 0.610865f;
    sfVector2f iso_point;

    iso_point.x = cosf(angle_x) * x - cosf(angle_x) * y;
    iso_point.y = sinf(angle_y) * y + sinf(angle_y) * x - z;
    return iso_point;
}
