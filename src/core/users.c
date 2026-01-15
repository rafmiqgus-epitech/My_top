/*
** EPITECH PROJECT, 2026
** users.c
** File description:
** users
*/

#include <utmp.h>
#include <fcntl.h>
#include <unistd.h>
#include "../../include/my_top.h"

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
