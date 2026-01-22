/*
** EPITECH PROJECT, 2026
** process.c
** File description:
** process handling
*/

#include "../../include/core/process.h"
#include "../../include/my_top.h"
#include <stdlib.h>
#include <dirent.h>
#include <stdio.h>
#include <strings.h>
#include <errno.h>
#include <stdbool.h>


void process_list_clear(process_list_t *list)
{
    process_node_t *current = list->head;
    process_node_t *next = NULL;

    if (current == NULL)
        return;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
    list->size = 0;
}

static void process_list_push(process_node_t *process_node,
    process_list_t *list)
{
    process_node_t *current;

    if (list == NULL || process_node == NULL)
        return;
    if (list->head == NULL) {
        list->head = process_node;
        list->size++;
        return;
    }
    current = list->head;
    for (; current->next != NULL; current = current->next);
    current->next = process_node;
    list->size++;
}

static bool process_build(int pid, process_t *process)
{
    if (process == NULL)
        return false;
    process->pid = pid;
    if (!read_process_stat(pid, process))
        return false;
    if (!read_process_statm(pid, process))
        return false;
    if (!read_process_status(pid, process))
        return false;
    if (!read_process_cmdline(pid, process))
        return false;
    return true;
}

static void process_list_split(process_node_t *source,
    process_node_t **front, process_node_t **back)
{
    process_node_t *slow = source;
    process_node_t *fast = source->next;

    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    *front = source;
    *back = slow->next;
    slow->next = NULL;
}

static process_node_t *process_list_merge(process_node_t *left,
    process_node_t *right)
{
    process_node_t *result;

    if (!left)
        return right;
    if (!right)
        return left;
    if (left->proc.cpu_percent >= right->proc.cpu_percent) {
        result = left;
        result->next = process_list_merge(left->next, right);
        return result;
    }
    result = right;
    result->next = process_list_merge(left, right->next);
    return result;
}

static void process_list_sort(process_list_t *list)
{
    process_node_t *left;
    process_node_t *right;
    process_list_t left_list = {0};
    process_list_t right_list = {0};

    if (!list || !list->head || !list->head->next)
        return;
    process_list_split(list->head, &left, &right);
    left_list.head = left;
    right_list.head = right;
    process_list_sort(&left_list);
    process_list_sort(&right_list);
    list->head = process_list_merge(left_list.head, right_list.head);
}

static void process_entry(struct dirent *entry, process_list_t *list)
{
    char *endptr;
    int pid;
    process_t process;
    process_node_t *process_node;

    errno = 0;
    pid = strtol(entry->d_name, &endptr, 10);
    if (*endptr != '\0' || endptr == entry->d_name || errno == ERANGE)
        return;
    if (!process_build(pid, &process))
        return;
    process_node = malloc(sizeof(process_node_t));
    if (!process_node) {
        perror("process_node malloc");
        return;
    }
    process_node->proc = process;
    process_node->next = NULL;
    process_list_push(process_node, list);
    return;
}

int process_list_build(process_list_t *list)
{
    DIR *proc_dir = opendir("/proc");
    struct dirent *entry;

    if (proc_dir == NULL)
        return ERROR_CODE;
    entry = readdir(proc_dir);
    while (entry != NULL) {
        if (entry->d_name[0] >= '0' && entry->d_name[0] <= '9')
            process_entry(entry, list);
        entry = readdir(proc_dir);
    }
    closedir(proc_dir);
    process_list_sort(list);
    return SUCCESS_CODE;
}

int process_list_refresh(process_list_t *list)
{
    if (!list)
        return ERROR_CODE;
    process_list_clear(list);
    return process_list_build(list);
}
