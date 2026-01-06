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

static void display_header(info_t *info, struct tm *tm, char *uptime)
{
    mvprintw(0, 0, "top - %02d:%02d:%02d %s, %d user%s, "
        "load average: %.2f, %.2f, %.2f",
        tm->tm_hour, tm->tm_min, tm->tm_sec, uptime,
        count_user(), count_user() > 1 ? "s" : "",
        info->loadavg[0], info->loadavg[1], info->loadavg[2]);
}

static void display_tasks(info_t *info)
{
    mvprintw(1, 0, "Tasks: %d total, %d running, %d sleeping, "
        "%d stopped, %d zombie",
        info->total_tasks, info->running_tasks, info->sleeping_tasks,
        info->stopped_tasks, info->zombie_tasks);
}

static int display_info(info_t *info)
{
    char uptime_str[128];
    time_t now;
    struct tm *timeinfo;

    time(&now);
    timeinfo = localtime(&now);
    if (read_uptime(&info->uptime) == ERROR_CODE)
        return ERROR_CODE;
    format_uptime(info->uptime, uptime_str);
    if (read_loadavg(info->loadavg) == ERROR_CODE)
        return ERROR_CODE;
    display_header(info, timeinfo, uptime_str);
    if (read_tasks(info) == ERROR_CODE)
        return ERROR_CODE;
    display_tasks(info);
    refresh();
    return SUCCESS_CODE;
}

int my_top(void)
{
    info_t info = {0};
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
