/*
** EPITECH PROJECT, 2026
** rotate_yaw_pitch.c
** File description:
** Function to rotate a vector by yaw and pitch angles
*/
#include <SFML/Graphics.h>
#include <math.h>
#include "utils.h"

sfVector3f rotate_yaw_pitch(const sfVector3f *v, const sfVector3f *angles)
{
    sfVector3f initial = *v;
    sfVector3f result;
    float cos_y = cosf(angles->y);
    float sin_y = sinf(angles->y);
    float x1 = cos_y * initial.x + sin_y * initial.y;
    float y1 = -sin_y * initial.x + cos_y * initial.y;
    float cos_x = cosf(angles->x);
    float sin_x = sinf(angles->x);
    float z2 = cos_x * initial.z - sin_x * y1;
    float y2 = sin_x * initial.z + cos_x * y1;

    result.x = x1;
    result.y = y2;
    result.z = z2;
    return result;
}
