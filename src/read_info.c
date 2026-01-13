/*
** EPITECH PROJECT, 2026
** my_top
** File description:
** all function for read info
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

int read_loadavg(double loadavg[3])
{
    FILE *file = fopen("/proc/loadavg", "r");

    if (file == NULL) {
        my_perror("Error opening /proc/loadavg");
        return ERROR_CODE;
    }
    if (fscanf(file, "%lf %lf %lf",
            &loadavg[0], &loadavg[1], &loadavg[2]) != 3) {
        my_perror("Error reading load averages");
        fclose(file);
        return ERROR_CODE;
    }
    fclose(file);
    return SUCCESS_CODE;
}

int read_stats(cpu_stats_t *stats)
{
    FILE *file = fopen("/proc/stat", "r");

    if (file == NULL) {
        my_perror("Error opening /proc/stat");
        return ERROR_CODE;
    }
    if (fscanf(file, "cpu  %lu %lu %lu %lu %lu %lu %lu %lu",
            &stats->user, &stats->nice, &stats->system, &stats->idle,
            &stats->iowait, &stats->irq, &stats->softirq, &stats->steal) != 8) {
        my_perror("Error reading CPU stats");
        fclose(file);
        return ERROR_CODE;
    }
    fclose(file);
    return SUCCESS_CODE;
}

int count_user(void)
{
    struct utmp entry;
    int user_count = 0;
    int fd = open("/var/run/utmp", O_RDONLY);

    if (fd == -1) {
        return ERROR_CODE;
    }
    while (read(fd, &entry, sizeof(entry)) == sizeof(entry)) {
        if (entry.ut_type == USER_PROCESS) {
            user_count++;
        }
    }
    close(fd);
    return user_count;
}

static void count_task_state(char state, info_t *info)
{
    info->total_tasks++;
    if (state == 'R')
        info->running_tasks++;
    if (state == 'S' || state == 'D')
        info->sleeping_tasks++;
    if (state == 'T')
        info->stopped_tasks++;
    if (state == 'Z')
        info->zombie_tasks++;
}

static void process_entry(struct dirent *entry, info_t *info)
{
    char path[256];
    FILE *stat_file;
    char state;

    snprintf(path, sizeof(path), "/proc/%s/stat", entry->d_name);
    stat_file = fopen(path, "r");
    if (stat_file == NULL)
        return;
    fscanf(stat_file, "%*d %*s %c", &state);
    fclose(stat_file);
    count_task_state(state, info);
}

int read_tasks(info_t *info)
{
    DIR *proc_dir = opendir("/proc");
    struct dirent *entry;

    if (proc_dir == NULL)
        return ERROR_CODE;
    entry = readdir(proc_dir);
    while (entry != NULL) {
        if (entry->d_name[0] >= '0' && entry->d_name[0] <= '9')
            process_entry(entry, info);
        entry = readdir(proc_dir);
    }
    closedir(proc_dir);
    return SUCCESS_CODE;
}
