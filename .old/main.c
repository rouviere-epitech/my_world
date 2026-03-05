/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** main
*/

#include "my.h"

int main(int argc, char *argv[])
{
    if (argc == 2 && my_strcmp(argv[1], "-h") == 0)
        return display_usage();
    if (argc != 1)
        return display_error();
    return game_screen();
}
