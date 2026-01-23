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
#include <stdlib.h>
#include <stdbool.h>

static int handle_flag(char flag, char *next, config_t *cfg, bool *show_help)
{
    if (flag == 'h')
        *show_help = true;
    if (flag == 'U' && next)
        cfg->username = next;
    if (flag == 'd' && next) {
        cfg->delay = atof(next);
        if (cfg->delay <= 0.0)
            return ERROR_CODE;
    }
    if (flag == 'n' && next) {
        cfg->max_frames = my_getnbr(next);
        if (cfg->max_frames <= 0)
            return ERROR_CODE;
    }
    return SUCCESS_CODE;
}

parse_status_t parse_args(int argc, char **argv, config_t *cfg)
{
    int i = 1;
    bool show_help = false;
    char *next;

    while (i < argc) {
        if (argv[i][0] != '-')
            return PARSE_ERROR;
        next = (i + 1 < argc) ? argv[i + 1] : NULL;
        if (handle_flag(argv[i][1], next, cfg, &show_help) == PARSE_ERROR)
            return PARSE_ERROR;
        if (argv[i][1] != 'h' && next && next[0] != '-')
            i++;
        i++;
    }
    if (show_help)
        return PARSE_HELP;
    return PARSE_OK;
}
