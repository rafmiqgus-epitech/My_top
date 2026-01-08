/*
** EPITECH PROJECT, 2026
** my_top
** File description:
** main file
*/

#include "my.h"

int usage(void)
{
    printf("Usage: \n   ./my_top [options]\n"
        "\nOptions:\n"
        "    -h          Display this help message\n"
        "    -U          Display username\n"
        "    -d          Display delay\n"
        "    -n          Display frame number\n");
    return SUCCESS_CODE;
}

static int parse_delay(char *str)
{
    int value;

    if (str == NULL)
        return -1;
    value = my_getnbr(str);
    if (value <= 0)
        return -1;
    return value;
}

static int handle_flag(char flag, char *next, config_t *cfg, int *show_help)
{
    if (flag == 'h')
        *show_help = 1;
    if (flag == 'U' && next)
        cfg->username = next;
    if (flag == 'd' && next) {
        cfg->delay = parse_delay(next);
        if (cfg->delay == -1)
            return ERROR_CODE;
    }
    if (flag == 'n' && next) {
        cfg->max_frames = my_getnbr(next);
        if (cfg->max_frames <= 0)
            return ERROR_CODE;
    }
    return SUCCESS_CODE;
}

static int parse_args(int argc, char **argv, config_t *cfg)
{
    int i = 1;
    int show_help = 0;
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
    if (show_help)
        return usage();
    return SUCCESS_CODE;
}

int main(int argc, char **argv)
{
    config_t cfg = {3, NULL, -1};

    if (argc > 1) {
        if (parse_args(argc, argv, &cfg) != 0)
            return ERROR_CODE;
    }
    return my_top_with_delay(cfg.delay);
}
