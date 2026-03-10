/*
** EPITECH PROJECT, 2026
** utils.h
** File description:
** Utility functions and definitions for the MyWorld project
*/
#ifndef UTILS_H
    #define UTILS_H
    #include <SFML/System.h>
    #include <stdbool.h>
    #include "world/block.h"

int my_strlen(char const *str);
void blocks_quicksort(block_t **blocks, int low, int high);
void chunks_quicksort(chunk_t **chunks, int low, int high);
void add_vectors(const sfVector3f *a, const sfVector3f *b, sfVector3f *result);
void rotate_yaw_pitch(const sfVector3f *v, const sfVector3f *angles,
    sfVector3f *result);
float sfvector3f_distance(sfVector3f *a, sfVector3f *b);
bool vector3f_equals(const sfVector3f *a, const sfVector3f *b);
float vector3i_distance(vector3i_t *a, vector3i_t *b);
vector3i_t get_block_pos_from_vector(sfVector3f *vector);
int get_procedural_height(int x, int y);
int generate_chunk_trees(sfVector2i *chunk_pos, sfVector2i *trees[3]);

#endif /* UTILS_H */
