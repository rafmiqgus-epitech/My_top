/*
** EPITECH PROJECT, 2026
** my_top
** File description:
** all function for read info
*/

#include <stdio.h>
#include <utmp.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>
#include "../../include/my_top.h"
#include "../../include/core/system.h"

int read_uptime(unsigned long *uptime)
{
    double uptime_float;
    FILE *file = fopen("/proc/uptime", "r");

    if (file == NULL) {
        perror("Error opening /proc/uptime");
        return ERROR_CODE;
    }
    if (fscanf(file, "%lf", &uptime_float) != 1) {
        perror("Error reading uptime");
        fclose(file);
        return ERROR_CODE;
    }
    *uptime = (unsigned long)(uptime_float);
    fclose(file);
    return SUCCESS_CODE;
}

int read_loadavg(double loadavg[3])
{
    FILE *file = fopen("/proc/loadavg", "r");

    if (file == NULL) {
        perror("Error opening /proc/loadavg");
        return ERROR_CODE;
    }
    if (fscanf(file, "%lf %lf %lf",
            &loadavg[0], &loadavg[1], &loadavg[2]) != 3) {
        perror("Error reading load averages");
        fclose(file);
        return ERROR_CODE;
    }
    fclose(file);
    return SUCCESS_CODE;
}

int read_cpu_stat(cpu_info_t *stats)
{
    FILE *file = fopen("/proc/stat", "r");

    if (file == NULL) {
        perror("Error opening /proc/stat");
        return ERROR_CODE;
    }
    if (fscanf(file, "cpu  %lu %lu %lu %lu %lu %lu %lu %lu",
            &stats->user, &stats->nice, &stats->system, &stats->idle,
            &stats->iowait, &stats->irq, &stats->softirq, &stats->steal) != 8) {
        perror("Error reading CPU stats");
        fclose(file);
        return ERROR_CODE;
    }
    fclose(file);
    return SUCCESS_CODE;
}

static void parse_mem_field(char *label, unsigned long value,
    info_t *info, int *found)
{
    if (strcmp(label, "MemTotal:") == 0) {
        info->mem_info.mem_total = value;
        (*found)++;
    }
    if (strcmp(label, "MemFree:") == 0) {
        info->mem_info.mem_free = value;
        (*found)++;
    }
    if (strcmp(label, "Buffers:") == 0) {
        info->mem_info.buffers = value;
        (*found)++;
    }
    if (strcmp(label, "Cached:") == 0) {
        info->mem_info.cached = value;
        (*found)++;
    }
}

static void parse_swap_and_avail(char *label, unsigned long value,
    info_t *info, int *found)
{
    if (strcmp(label, "SwapTotal:") == 0) {
        info->mem_info.swap_total = value;
        (*found)++;
    }
    if (strcmp(label, "SwapFree:") == 0) {
        info->mem_info.swap_free = value;
        (*found)++;
    }
    if (strcmp(label, "MemAvailable:") == 0) {
        info->mem_info.mem_available = value;
        (*found)++;
    }
}

static int mem_error(char *msg)
{
    perror(msg);
    return ERROR_CODE;
}

int read_meminfo(info_t *info)
{
    FILE *file = fopen("/proc/meminfo", "r");
    char label[32];
    unsigned long value;
    char unit[8];
    int found = 0;

    if (file == NULL)
        return mem_error("Error opening /proc/meminfo");
    while (fscanf(file, "%31s %lu %7s", label, &value, unit) == 3) {
        parse_mem_field(label, value, info, &found);
        parse_swap_and_avail(label, value, info, &found);
        if (found == 7)
            break;
    }
    fclose(file);
    if (found < 7)
        return mem_error("Error reading memory info");
    return SUCCESS_CODE;
}
