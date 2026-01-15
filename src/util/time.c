/*
** EPITECH PROJECT, 2026
** time.h
** File description:
** time utils
*/

#include <stdio.h>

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
