/*
** EPITECH PROJECT, 2026
** system.h
** File description:
** system information handling
*/

#ifndef SYSTEM_H_
    #define SYSTEM_H_

    #include "process.h"
    #include <stdbool.h>

typedef struct cpu_info_s {
    unsigned long user;
    unsigned long nice;
    unsigned long system;
    unsigned long idle;
    unsigned long iowait;
    unsigned long irq;
    unsigned long softirq;
    unsigned long steal;
    float cpu_user_percent;
    float cpu_system_percent;
    float cpu_idle_percent;
    float cpu_nice_percent;
    float cpu_iowait_percent;
    float cpu_irq_percent;
    float cpu_softirq_percent;
    float cpu_steal_percent;
} cpu_info_t;

typedef struct mem_info_s {
    unsigned long mem_total;
    unsigned long mem_free;
    unsigned long buffers;
    unsigned long cached;
    unsigned long swap_total;
    unsigned long swap_free;
    unsigned long mem_available;
} mem_info_t;

typedef struct info_s {
    unsigned long uptime;
    double loadavg[3];
    int total_tasks;
    int running_tasks;
    int sleeping_tasks;
    int stopped_tasks;
    int zombie_tasks;
    cpu_info_t prev_cpu_stats;
    cpu_info_t curr_cpu_stats;
    mem_info_t mem_info;
    process_list_t process_list;
} info_t;

int update_info(info_t *info, char *uptime_str);

#endif // !SYSTEM_H_
