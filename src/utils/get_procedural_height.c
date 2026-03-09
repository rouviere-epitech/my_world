/*
** EPITECH PROJECT, 2026
** get_procedural_height.c
** File description:
** Function to generate procedural height based on Perlin-like noise
*/
#include <math.h>
#include "utils.h"

static float hash(int x, int y)
{
    int n = x * 374761393 + y * 668265263;
    n = (n ^ (n >> 13)) * 1274126177;
    return (float)(n & 0xffff) / 65535.0f;
}

static float lerp(float a, float b, float t)
{
    return a + t * (b - a);
}

static float smooth(float t)
{
    return t * t * (3 - 2 * t);
}

static float value_noise(float x, float y)
{
    int xi = (int)floorf(x);
    int yi = (int)floorf(y);

    float xf = x - xi;
    float yf = y - yi;

    float v00 = hash(xi, yi);
    float v10 = hash(xi + 1, yi);
    float v01 = hash(xi, yi + 1);
    float v11 = hash(xi + 1, yi + 1);

    float u = smooth(xf);
    float v = smooth(yf);

    float x1 = lerp(v00, v10, u);
    float x2 = lerp(v01, v11, u);

    return lerp(x1, x2, v);
}

int get_procedural_height(int x, int y)
{
    float scale = 0.08f;
    float amplitude = 6.0f;

    float n = value_noise(x * scale, y * scale);

    return (int)(n * amplitude);
}
