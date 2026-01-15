/*
** EPITECH PROJECT, 2026
** my_top
** File description:
** main file
*/

#include "../include/my_top.h"
#include "../include/cli.h"
#include <stddef.h>

int main(int argc, char **argv)
{
    config_t cfg = { .delay = 3, .max_frames = 0, .username = NULL};

    if (parse_args(argc, argv, &cfg) == ERROR_CODE)
        return ERROR_CODE;
    return run_my_top(&cfg);
}
