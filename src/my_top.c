/*
** EPITECH PROJECT, 2026
** my_top
** File description:
** my_top core program ( no flag )
*/

#include "my.h"

int read_uptime(unsigned long *uptime)
{
    double uptime_float;
    FILE *file = fopen("/proc/uptime", "r");

    if (file == NULL) {
        my_perror("Error opening /proc/uptime");
        return ERROR_CODE;
    }
    if (fscanf(file, "%lf", &uptime_float) != 1) {
        my_perror("Error reading uptime");
        fclose(file);
        return ERROR_CODE;
    }
    *uptime = (unsigned long)(uptime_float);
    fclose(file);
    return SUCCESS_CODE;
}

static void init_ncurses(void)
{
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    timeout(3000);
}

static int display_info(info_t *info)
{
    if (read_uptime(&info->uptime) == ERROR_CODE)
        return ERROR_CODE;
    mvprintw(0, 0, "Uptime: %lu seconds", info->uptime);
    refresh();
    return SUCCESS_CODE;
}

int my_top(void)
{
    info_t info;
    int ch;

    init_ncurses();
    while (1) {
        erase();
        if (display_info(&info) == ERROR_CODE) {
            endwin();
            return ERROR_CODE;
        }
        ch = getch();
        if (ch == 'q' || ch == 'Q')
            break;
    }
    endwin();
    return SUCCESS_CODE;
}
