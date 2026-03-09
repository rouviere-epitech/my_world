/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** chunks_quicksort
*/
#include "world/chunk.h"

static int partition(chunk_t **chunks, int low, int high)
{
    int pivot_index = low + (high - low) / 2;
    chunk_t *temp = chunks[pivot_index];
    float pivot = 0.0f;
    int i = low - 1;

    chunks[pivot_index] = chunks[high];
    chunks[high] = temp;
    pivot = chunks[high]->camera_depth;
    for (int j = low; j < high; j++) {
        if (chunks[j]->camera_depth > pivot) {
            i++;
            temp = chunks[i];
            chunks[i] = chunks[j];
            chunks[j] = temp;
        }
    }
    temp = chunks[i + 1];
    chunks[i + 1] = chunks[high];
    chunks[high] = temp;
    return i + 1;
}

void chunks_quicksort(chunk_t **chunks, int low, int high)
{
    int pi = 0;

    if (low < high) {
        pi = partition(chunks, low, high);
        chunks_quicksort(chunks, low, pi - 1);
        chunks_quicksort(chunks, pi + 1, high);
    }
}
