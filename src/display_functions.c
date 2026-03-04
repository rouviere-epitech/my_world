/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

int display_usage(void)
{
    my_putstr("World simulation\n");
    my_putstr("USAGE\n");
    my_putstr("     ./world (no options)\n");
    return 0;
}

int display_error(void)
{
    my_putstr("./my_world: no arguments are required\n");
    my_putstr("retry with -h\n");
    return 84;
}
