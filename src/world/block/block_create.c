/*
** EPITECH PROJECT, 2026
** block_create.c
** File description:
** Block creation and initialization functions
*/
#include <SFML/Graphics/Color.h>
#include <stdlib.h>
#include "main.h"
#include "vector3i.h"
#include "world/block.h"
#include "world/contracts.h"

static int create_faces(block_t *block)
{
    sfVertex vertex;

    vertex.position.x = 0;
    vertex.position.y = 0;
    vertex.color = sfGreen;
    for (int i = 0; i < 6; i++) {
        block->faces[i] = sfVertexArray_create();
        if (!block->faces[i])
            return ERROR;
        sfVertexArray_setPrimitiveType(block->faces[i], sfQuads);
        for (int j = 0; j < 4; j++)
            sfVertexArray_append(block->faces[i], vertex);
    }
    return SUCCESS;
}

block_t *block_create(vector3i_t *pos)
{
    block_t *block = malloc(sizeof(block_t));

    if (!block)
        return NULL;
    block->pos = *pos;
    for (int i = 0; i < 6; i++)
        block->faces[i] = NULL;
    if (create_faces(block) == ERROR) {
        block_destroy(block);
        return NULL;
    }
    return block;
}
