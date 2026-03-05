/*
** EPITECH PROJECT, 2026
** G-ING-200-MPL-2-1-myworld-3
** File description:
** display_functions
*/

#include "my.h"

int display_usage(void)
{
    if (my_putstr("World simulation\n"))
        return ERROR;
    if (my_putstr("USAGE\n"))
        return ERROR;
    if (my_putstr("     ./world (no options)\n"))
        return ERROR;
    return SUCCESS;
}

int display_error(void)
{
    if (my_putstr("./my_world: no arguments are required\n"))
        return ERROR;
    if (my_putstr("retry with -h\n"))
        return ERROR;
    return ERROR;
}
