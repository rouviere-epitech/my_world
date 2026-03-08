/*
** EPITECH PROJECT, 2026
** block_destroy.c
** File description:
** Block destruction functions
*/
#include <stdlib.h>
#include "world/block.h"
#include "world/contracts.h"

void block_destroy(block_t *block)
{
    if (!block)
        return;
    for (int i = 0; i < 6; i++) {
        if (block->faces[i].vertices)
            sfVertexArray_destroy(block->faces[i].vertices);
    }
    free(block);
}
