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
sfVector3f add_vectors(const sfVector3f *a, const sfVector3f *b);
sfVector3f rotate_yaw_pitch(const sfVector3f *v, const sfVector3f *angles);
float sfVector3f_distance(sfVector3f *a, sfVector3f *b);
bool vector3i_cmp(vector3i_t a, vector3i_t b);
float vector3i_distance(vector3i_t *a, vector3i_t *b);
vector3i_t get_block_pos(sfVector3f *vector);

sfVector3f get_ray_tDelta(sfVector3f *direction);
vector3i_t get_ray_step(sfVector3f *direction);
sfVector3f
get_ray_tMax(sfVector3f *origin, sfVector3f *direction, vector3i_t *step);
sfVector3f get_ray_pos(sfVector3f *origin, sfVector3f *direction, float t);
void calcualte_ray_next_step(vector3i_t *voxel,
    vector3i_t *step,
    sfVector3f *tMax,
    sfVector3f *tDelta);

#endif /* UTILS_H */
