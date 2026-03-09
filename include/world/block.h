/*
** EPITECH PROJECT, 2026
** world/block.h
** File description:
** Block structure definition
*/
#ifndef BLOCK_H
    #define BLOCK_H
    #include <SFML/Graphics.h>
    #include <stdbool.h>
    #include "game/contracts.h"
    #include "world/contracts.h"
    #include "vector3i.h"
    #include "camera/camera.h"
    #include "registry/item.h"
    #define SUBDIVISIONS 3

static const int FACE_CORNER_INDICES[6][4] = {
    {0, 1, 2, 3},
    {4, 5, 6, 7},
    {0, 1, 5, 4},
    {3, 2, 6, 7},
    {0, 3, 7, 4},
    {1, 2, 6, 5},
};

static const sfVector3f CORNERS[8] = {{0, 0, 0},
    {1, 0, 0},
    {1, 1, 0},
    {0, 1, 0},
    {0, 0, 1},
    {1, 0, 1},
    {1, 1, 1},
    {0, 1, 1}};

typedef enum face_type_e {
    FACE_BOTTOM,
    FACE_TOP,
    FACE_FRONT,
    FACE_BACK,
    FACE_LEFT,
    FACE_RIGHT
} face_type_t;

typedef struct block_corner_s {
    vector3i_t pos;
    sfVector2f projected_pos;
    bool visible;
} block_corner_t;

typedef struct block_face_s {
    face_type_t type;
    sfVertexArray *vertices;
    block_corner_t *corners[4];
    sfRenderStates states;
    bool occluded;
    bool front_facing;
    bool visible;
} block_face_t;

typedef struct block_s {
    item_t *item;
    block_face_t faces[6];
    block_corner_t corners[8];
    vector3i_t pos;
    float camera_depth;
    bool has_visible_faces;
    world_t *world;
} block_t;

block_t *block_create(world_t *world, vector3i_t *pos, item_t *item);
void block_update(game_t *game, block_t *block);
int block_render(game_t *game, block_t *block);
void block_destroy(block_t *block);
void block_get_neighbor_pos(block_t *block, face_type_t face,
    vector3i_t *out);
block_t *block_get_neighbor(block_t *block, face_type_t face);
float block_calculate_depth(block_t *block, camera_t *camera);

int block_face_init(block_t *block, int i);
void block_face_update(game_t *game, block_t *block, block_face_t *face);
face_type_t block_face_get_opposite(face_type_t type);
void block_face_render_border(game_t *game,
    block_face_t *face,
    bool is_target);

#endif /* BLOCK_H */
