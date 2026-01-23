/*
** EPITECH PROJECT, 2026
** my_top
** File description:
** all display function
*/

#include "../../include/my_top.h"
#include "../../include/core/users.h"
#include "../../include/core/system.h"
#include "../../include/ui/draw.h"
#include <ncurses.h>
#include <time.h>

static void display_header(info_t *info, struct tm *tm, char *uptime)
{
    printw("top - %02d:%02d:%02d %s, %d user%s, "
        "load average: %.2f, %.2f, %.2f\n",
        tm->tm_hour, tm->tm_min, tm->tm_sec, uptime,
        count_user(), count_user() > 1 ? "s" : "",
        info->loadavg[0], info->loadavg[1], info->loadavg[2]);
}

static void display_tasks(info_t *info)
{
    printw("Tasks: %d total, %d running, %d sleeping, "
        "%d stopped, %d zombie\n",
        info->total_tasks, info->running_tasks, info->sleeping_tasks,
        info->stopped_tasks, info->zombie_tasks);
}

static void display_cpu(info_t *info)
{
    printw("%%Cpu(s): %.1f us, %.1f sy, %.1f ni, %.1f id, "
        "%.1f wa, %.1f hi, %.1f si, %.1f st\n",
        info->curr_cpu_stats.cpu_user_percent,
        info->curr_cpu_stats.cpu_system_percent,
        info->curr_cpu_stats.cpu_nice_percent,
        info->curr_cpu_stats.cpu_idle_percent,
        info->curr_cpu_stats.cpu_iowait_percent,
        info->curr_cpu_stats.cpu_irq_percent,
        info->curr_cpu_stats.cpu_softirq_percent,
        info->curr_cpu_stats.cpu_steal_percent);
}

static void display_meminfo(info_t *info)
{
    printw("MiB Mem : %lu total, %lu free, %lu buffers, %lu cached\n",
        info->mem_info.mem_total / 1024,
        info->mem_info.mem_free / 1024,
        info->mem_info.buffers / 1024,
        info->mem_info.cached / 1024);
}

static void display_swapinfo(info_t *info)
{
    printw("MiB Swap: %lu total, %lu free, %lu used. "
        "%lu avail Mem\n",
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
    printw("\n%5s %-9s %3s %3s %8s %6s %6s %c %5s %4s %7s %s",
        "PID", "USER", "PR", "NI", "VIRT", "RES", "SHR", 'S',
        "%CPU", "%MEM", "TIME+", "COMMAND");
    for (i = getcurx(stdscr); i < max_x; i++)
        printw(" ");
    attroff(A_REVERSE);
    printw("\n");
}

int display_info(info_t *info, struct tm *timeinfo, const char *uptime_str,
    const char *username)
{
    display_header(info, timeinfo, (char *)uptime_str);
    display_tasks(info);
    display_cpu(info);
    display_meminfo(info);
    display_swapinfo(info);
    display_process_header();
    display_processes(&info->process_list, username);
    return SUCCESS_CODE;
}
