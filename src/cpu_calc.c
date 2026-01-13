/*
** EPITECH PROJECT, 2026
** my_top
** File description:
** CPU calculations
*/

#include "my.h"

static void calc_cpu_basic(info_t *info, unsigned long total_delta)
{
    info->cpu_user_percent = ((info->curr_cpu_stats.user -
            info->prev_cpu_stats.user) * 100.0) / total_delta;
    info->cpu_system_percent = ((info->curr_cpu_stats.system -
            info->prev_cpu_stats.system) * 100.0) / total_delta;
    info->cpu_idle_percent = ((info->curr_cpu_stats.idle -
            info->prev_cpu_stats.idle) * 100.0) / total_delta;
    info->cpu_nice_percent = ((info->curr_cpu_stats.nice -
            info->prev_cpu_stats.nice) * 100.0) / total_delta;
}

static void calc_cpu_advanced(info_t *info, unsigned long total_delta)
{
    info->cpu_iowait_percent = ((info->curr_cpu_stats.iowait -
            info->prev_cpu_stats.iowait) * 100.0) / total_delta;
    info->cpu_irq_percent = ((info->curr_cpu_stats.irq -
            info->prev_cpu_stats.irq) * 100.0) / total_delta;
    info->cpu_softirq_percent = ((info->curr_cpu_stats.softirq -
            info->prev_cpu_stats.softirq) * 100.0) / total_delta;
    info->cpu_steal_percent = ((info->curr_cpu_stats.steal -
            info->prev_cpu_stats.steal) * 100.0) / total_delta;
}

void calculate_cpu_percent(info_t *info)
{
    unsigned long prev_total;
    unsigned long curr_total;
    unsigned long total_delta;

    prev_total = info->prev_cpu_stats.user + info->prev_cpu_stats.nice +
        info->prev_cpu_stats.system + info->prev_cpu_stats.idle +
        info->prev_cpu_stats.iowait + info->prev_cpu_stats.irq +
        info->prev_cpu_stats.softirq + info->prev_cpu_stats.steal;
    curr_total = info->curr_cpu_stats.user + info->curr_cpu_stats.nice +
        info->curr_cpu_stats.system + info->curr_cpu_stats.idle +
        info->curr_cpu_stats.iowait + info->curr_cpu_stats.irq +
        info->curr_cpu_stats.softirq + info->curr_cpu_stats.steal;
    total_delta = curr_total - prev_total;
    if (total_delta == 0)
        return;
    calc_cpu_basic(info, total_delta);
    calc_cpu_advanced(info, total_delta);
}
