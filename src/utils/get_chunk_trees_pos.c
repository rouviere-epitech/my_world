/*
** EPITECH PROJECT, 2026
** get_chunk_trees_pos.c
** File description:
** Function to generate random tree positions in a chunk
*/
#include <SFML/System/Vector2.h>
#include "utils.h"
#include "world/chunk.h"

static unsigned int hash(int x, int y, int seed)
{
    unsigned int h = x * 374761393u + y * 668265263u + seed * 982451653u;

    h = (h ^ (h >> 13)) * 1274126177u;
    return h;
}

static float randf(unsigned int *state)
{
    *state = *state * 1664525u + 1013904223u;
    return (*state & 0xffff) / 65535.0f;
}

static int is_position_valid(sfVector2i *pos, sfVector2i *trees[3], int count)
{
    sfVector2i d_pos;

    for (int i = 0; i < count; i++) {
        d_pos.x = trees[i]->x - pos->x;
        d_pos.y = trees[i]->y - pos->y;
        if (d_pos.x * d_pos.x + d_pos.y * d_pos.y < 9)
            return 0;
    }
    return 1;
}

int generate_chunk_trees(sfVector2i *chunk_pos, sfVector2i *trees[3])
{
    unsigned int rng = hash(chunk_pos->x, chunk_pos->y, 1337);
    int count = 2 + (rng % 2);
    int placed = 0;
    sfVector2i pos = {0, 0};
    int ok = 0;

    while (placed < count) {
        pos.x = 3 + randf(&rng) * (CHUNK_SIZE - 6);
        pos.y = 3 + randf(&rng) * (CHUNK_SIZE - 6);
        ok = is_position_valid(&pos, trees, placed);
        if (!ok)
            continue;
        trees[placed]->x = pos.x + chunk_pos->x * CHUNK_SIZE;
        trees[placed]->y = pos.y + chunk_pos->y * CHUNK_SIZE;
        placed++;
    }
    return placed;
}
