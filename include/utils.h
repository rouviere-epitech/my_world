/*
** EPITECH PROJECT, 2026
** utils.h
** File description:
** Utility functions and definitions for the MyWorld project
*/
#ifndef UTILS_H
    #define UTILS_H
    #include <SFML/System/Vector3.h>
    #include <stdbool.h>
    #include "world/block.h"

int my_strlen(char const *str);
void blocks_quicksort(block_t **blocks, int low, int high);
void chunks_quicksort(chunk_t **chunks, int low, int high);
sfVector3f add_vectors(const sfVector3f *a, const sfVector3f *b);
sfVector3f rotate_yaw_pitch(const sfVector3f *v, const sfVector3f *angles);
float sfVector3f_distance(sfVector3f *a, sfVector3f *b);
bool vector3i_cmp(vector3i_t a, vector3i_t b);
float vector3i_distance(vector3i_t *a, vector3i_t *b);

#endif /* UTILS_H */
