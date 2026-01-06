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
    char uptime_str[128];
    time_t now;
    struct tm *timeinfo;
    int users;

    time(&now);
    timeinfo = localtime(&now);
    if (read_uptime(&info->uptime) == ERROR_CODE)
        return ERROR_CODE;
    format_uptime(info->uptime, uptime_str);
    users = count_user();
    if (read_loadavg(info->loadavg) == ERROR_CODE)
        return ERROR_CODE;
    mvprintw(0, 0, "top - %02d:%02d:%02d %s, %d user%s, "
        "load average: %.2f, %.2f, %.2f",
        timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec,
        uptime_str, users, users > 1 ? "s" : "",
        info->loadavg[0], info->loadavg[1], info->loadavg[2]);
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
