/*
** EPITECH PROJECT, 2026
** draw_process.c
** File description:
** display process list functions
*/

#include "../../include/my_top.h"
#include <ncurses.h>
#include <unistd.h>
#include <string.h>

static char *get_short_command(char *command, char *short_cmd)
{
    char *last_slash;
    char *space;

    if (command[0] == '[')
        return command;
    last_slash = strrchr(command, '/');
    if (last_slash)
        strncpy(short_cmd, last_slash + 1, 255);
    else
        strncpy(short_cmd, command, 255);
    short_cmd[255] = '\0';
    space = strchr(short_cmd, ' ');
    if (space)
        *space = '\0';
    return short_cmd;
}

static void format_memory(unsigned long kb, char *buffer, size_t size)
{
    if (kb >= 10485760)
        snprintf(buffer, size, "%6.1fg", kb / 1048576.0);
    else if (kb >= 1048576)
        snprintf(buffer, size, "%6.2fg", kb / 1048576.0);
    else
        snprintf(buffer, size, "%7lu", kb);
}

static void print_process_line(process_node_t *node, char *virt, char *cmd)
{
    unsigned long ts;

    ts = node->proc.total_time / sysconf(_SC_CLK_TCK);
    format_memory(node->proc.virtual_mem, virt, 16);
    printw("%5d %-9s %3d %3d %8s %6lu %6lu %c %5.1f %4.1f %4lu:%02lu %s\n",
        node->proc.pid, node->proc.user, node->proc.priority,
        node->proc.nice, virt, node->proc.resident_mem,
        node->proc.shared_mem, node->proc.state, node->proc.cpu_percent,
        node->proc.mem_percent, ts / 60, ts % 60, cmd);
}

void display_processes(process_list_t *list, const char *username)
{
    process_node_t *current = list->head;
    int max_y;
    int max_x;
    int cmd_w;
    char cmd_buf[256];
    char short_cmd[256];
    char virt_str[16];

    max_y = getmaxy(stdscr);
    max_x = getmaxx(stdscr);
    cmd_w = (max_x - 76 < 10) ? 10 : max_x - 76;
    while (current != NULL && getcury(stdscr) < max_y - 1) {
        if (username && strcmp(current->proc.user, username) != 0) {
            current = current->next;
            continue;
        }
        snprintf(cmd_buf, cmd_w > 255 ? 255 : cmd_w, "%s",
            get_short_command(current->proc.command, short_cmd));
        print_process_line(current, virt_str, cmd_buf);
        current = current->next;
    }
}
