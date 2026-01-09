/*
** EPITECH PROJECT, 2026
** my_top
** File description:
** all display function
*/

#include "my.h"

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

static void display_cpu(info_t *info)
{
    mvprintw(2, 0, "%%Cpu(s): %.1f us, %.1f sy, %.1f ni, %.1f id, "
        "%.1f wa, %.1f hi, %.1f si, %.1f st",
        info->cpu_user_percent, info->cpu_system_percent,
        info->cpu_nice_percent, info->cpu_idle_percent,
        info->cpu_iowait_percent, info->cpu_irq_percent,
        info->cpu_softirq_percent, info->cpu_steal_percent);
}

static void display_meminfo(info_t *info)
{
    mvprintw(3, 0, "MiB Mem : %lu total, %lu free, %lu buffers, %lu cached",
        info->mem_info.mem_total / 1024,
        info->mem_info.mem_free / 1024,
        info->mem_info.buffers / 1024,
        info->mem_info.cached / 1024);
}

static void display_swapinfo(info_t *info)
{
    mvprintw(4, 0, "MiB Swap: %lu total, %lu free, %lu used. "
        "%lu avail Mem",
        info->mem_info.swap_total / 1024,
        info->mem_info.swap_free / 1024,
        (info->mem_info.swap_total - info->mem_info.swap_free) / 1024,
        info->mem_info.mem_available / 1024);
}

static void display_process_header(void)
{
    int max_x;
    int i;

    getmaxyx(stdscr, i, max_x);
    attron(A_REVERSE);
    mvprintw(6, 0, "  PID USER      PR  NI    VIRT    RES    SHR S  %%CPU "
        "%%MEM     TIME+ COMMAND");
    for (i = getcurx(stdscr); i < max_x; i++)
        printw(" ");
    attroff(A_REVERSE);
}

static int refresh_system_info(info_t *info, char *uptime_str)
{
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
    if (read_meminfo(info) == ERROR_CODE)
        return ERROR_CODE;
    if (count_user() == ERROR_CODE)
        return ERROR_CODE;
    display_meminfo(info);
    return SUCCESS_CODE;
}

int display_info(info_t *info)
{
    char uptime_str[128];

    if (refresh_system_info(info, uptime_str) == ERROR_CODE)
        return ERROR_CODE;
    if (read_stats(&info->curr_cpu_stats) == ERROR_CODE)
        return ERROR_CODE;
    calculate_cpu_percent(info);
    info->prev_cpu_stats = info->curr_cpu_stats;
    display_cpu(info);
    display_swapinfo(info);
    display_process_header();
    refresh();
    return SUCCESS_CODE;
}
