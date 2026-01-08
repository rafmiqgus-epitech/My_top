/*
** EPITECH PROJECT, 2026
** my_top
** File description:
** my_top core program ( no flag )
*/

#include "my.h"

void format_uptime(unsigned long uptime, char *buffer)
{
    unsigned long days = uptime / 86400;
    unsigned long hours = (uptime % 86400) / 3600;
    unsigned long minutes = (uptime % 3600) / 60;

    if (days > 0) {
        if (hours > 0)
            sprintf(buffer, "up %lu days, %lu:%02lu", days, hours, minutes);
        else
            sprintf(buffer, "up %lu days, %lu min", days, minutes);
    } else if (hours > 0) {
        sprintf(buffer, "up %lu:%02lu", hours, minutes);
    } else {
        sprintf(buffer, "up %lu min", minutes);
    }
}

void init_ncurses(int delay)
{
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    mousemask(0, NULL);
    timeout(delay * 1000);
}

int handle_refresh(info_t *info)
{
    erase();
    if (display_info(info) == ERROR_CODE) {
        endwin();
        return ERROR_CODE;
    }
    return SUCCESS_CODE;
}

int my_top_with_delay(int delay)
{
    info_t info = {0};
    int ch;

    init_ncurses(delay);
    if (handle_refresh(&info) == ERROR_CODE)
        return ERROR_CODE;
    while (1) {
        ch = getch();
        if (ch == 'q' || ch == 'Q')
            break;
        if ((ch == ERR || ch == KEY_RESIZE) &&
            handle_refresh(&info) == ERROR_CODE)
            return ERROR_CODE;
    }
    endwin();
    return SUCCESS_CODE;
}

int my_top(void)
{
    return my_top_with_delay(3);
}
