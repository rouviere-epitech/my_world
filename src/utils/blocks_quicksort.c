/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** blocks_quicksort
*/

#include "world/world.h"
#include "main.h"
#include "world/block.h"
#include "array.h"

static int partition(block_t **blocks, int low, int high)
{
    int pivot_index = low + (high - low) / 2;
    block_t *temp = blocks[pivot_index];
    blocks[pivot_index] = blocks[high];
    blocks[high] = temp;
    float pivot = blocks[high]->camera_depth;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (blocks[j]->camera_depth > pivot) {
            i++;
            temp = blocks[i];
            blocks[i] = blocks[j];
            blocks[j] = temp;
        }
    }
    temp = blocks[i + 1];
    blocks[i + 1] = blocks[high];
    blocks[high] = temp;
    return i + 1;
}

void blocks_quicksort(block_t **blocks, int low, int high)
{
    if (low < high) {
        int pi = partition(blocks, low, high);
        blocks_quicksort(blocks, low, pi - 1);
        blocks_quicksort(blocks, pi + 1, high);
    }
}
