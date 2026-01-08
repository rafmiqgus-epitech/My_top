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

static int valid_flags(char **argv, int *delay, int argc)
{
    switch (argv[1][1]) {
        case 'h':
            return usage();
        case 'U':
            return username_flag();
        case 'd':
            if (argc < 3 || argv[2] == NULL)
                return ERROR_CODE;
            *delay = my_getnbr(argv[2]);
            if (*delay <= 0)
                return ERROR_CODE;
            return my_top_with_delay(*delay);
        case 'n':
            return frame_flag();
        default:
            return ERROR_CODE;
    }
}

int main(int argc, char **argv)
{
    int delay = 3;

    if (argc > 1 && argv[1][0] == '-')
        return valid_flags(argv, &delay, argc);
    return my_top();
}
