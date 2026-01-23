/*
** EPITECH PROJECT, 2026
** my_top
** File description:
** main file
*/

#include "../include/my_top.h"
#include "../include/cli.h"
#include <stddef.h>
#include <stdio.h>

static void print_usage(void)
{
    printf("Usage: \n   ./my_top [options]\n"
        "\nOptions:\n"
        "    -h          Display this help message\n"
        "    -U          Display username\n"
        "    -d          Display delay\n"
        "    -n          Display frame number\n");
}

int main(int argc, char **argv)
{
    config_t cfg = { .delay = 3.0, .max_frames = 0, .username = NULL};
    parse_status_t st = parse_args(argc, argv, &cfg);

    if (st == PARSE_ERROR)
        return ERROR_CODE;
    else if (st == PARSE_HELP) {
        print_usage();
        return SUCCESS_CODE;
    }
    return run_my_top(&cfg);
}
