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

static int valid_flags(char **argv)
{
    switch (argv[1][1]) {
        case 'h':
            return usage();
        case 'U':
            return username_flag();
        case 'd':
            return delay_flag();
        case 'n':
            return frame_flag();
        default:
            return ERROR_CODE;
    }
}

int main(int argc, char **argv)
{
    if (argc > 1 && argv[1][0] == '-')
        return valid_flags(argv);
    return my_top();
}
