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

int count_user(void)
{
    struct utmp entry;
    int user_count = 0;
    int fd = open("/var/run/utmp", O_RDONLY);

    if (fd == -1) {
        return 0;
    }
    while (read(fd, &entry, sizeof(entry)) == sizeof(entry)) {
        if (entry.ut_type == USER_PROCESS) {
            user_count++;
        }
    }
    close(fd);
    return user_count;
}
