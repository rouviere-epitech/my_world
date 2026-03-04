/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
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
