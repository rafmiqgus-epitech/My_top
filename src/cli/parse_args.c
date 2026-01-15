/*
** EPITECH PROJECT, 2026
** parse_args.c
** File description:
** cli input parsing
*/

#include "../../include/my_top.h"
#include "../../include/cli.h"
#include "../../include/my.h"
#include <stdio.h>
#include <stdbool.h>

static void print_usage(void)
{
    printf("Usage: \n   ./my_top [options]\n"
        "\nOptions:\n"
        "    -h          Display this help message\n"
        "    -U          Display username\n"
        "    -d          Display delay\n"
        "    -n          Display frame number\n");
}

static int handle_flag(char flag, char *next, config_t *cfg, bool *show_help)
{
    if (flag == 'h')
        *show_help = true;
    if (flag == 'U' && next)
        cfg->username = next;
    if (flag == 'd' && next) {
        cfg->delay = my_getnbr(next);
        if (cfg->delay <= 0)
            return ERROR_CODE;
    }
    if (flag == 'n' && next) {
        cfg->max_frames = my_getnbr(next);
        if (cfg->max_frames <= 0)
            return ERROR_CODE;
    }
    return SUCCESS_CODE;
}

int parse_args(int argc, char **argv, config_t *cfg)
{
    int i = 1;
    bool show_help = false;
    char *next;

    while (i < argc) {
        if (argv[i][0] != '-')
            return ERROR_CODE;
        next = (i + 1 < argc) ? argv[i + 1] : NULL;
        if (handle_flag(argv[i][1], next, cfg, &show_help) == ERROR_CODE)
            return ERROR_CODE;
        if (argv[i][1] != 'h' && next && next[0] != '-')
            i++;
        i++;
    }
    if (show_help) {
        print_usage();
        return SUCCESS_CODE;
    }
    return SUCCESS_CODE;
}
