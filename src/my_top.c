/*
** EPITECH PROJECT, 2026
** my_top
** File description:
** my_top core program ( no flag )
*/

#include "../include/cli.h"
#include "../include/my_top.h"
#include "../include/ui/ui.h"
#include "../include/core/system.h"
#include <ncurses.h>
#include <time.h>
#include <stdbool.h>

static int handle_frame_update(info_t *info, char uptime_str[128],
    int ch, time_t *now)
{
    struct tm *timeinfo;

    if (update_info(info, uptime_str) == ERROR_CODE)
        return ERROR_CODE;
    time(now);
    timeinfo = localtime(now);
    if ((ch == ERR || ch == KEY_RESIZE) &&
        ui_render_frame(info, timeinfo, uptime_str) == ERROR_CODE)
        return ERROR_CODE;
    return SUCCESS_CODE;
}

int my_top_loop(info_t *info, time_t *now, char uptime_str[128])
{
    int ch;

    while (true) {
        ch = getch();
        if (ch == 'q' || ch == 'Q')
            break;
        if (handle_frame_update(info, uptime_str, ch, now) == ERROR_CODE) {
            process_list_clear(&info->process_list);
            return ERROR_CODE;
        }
    }
    endwin();
    process_list_clear(&info->process_list);
    return SUCCESS_CODE;
}

int run_my_top(config_t *cfg)
{
    info_t info = {0};
    char uptime_str[128];
    time_t now;
    struct tm *timeinfo;

    time(&now);
    timeinfo = localtime(&now);
    if (update_info(&info, uptime_str) == ERROR_CODE)
        return ERROR_CODE;
    init_ncurses(cfg->delay);
    if (ui_render_frame(&info, timeinfo, uptime_str) == ERROR_CODE)
        return ERROR_CODE;
    return my_top_loop(&info, &now, uptime_str);
}
