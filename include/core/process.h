/*
** EPITECH PROJECT, 2026
** process.h
** File description:
** process handling
*/

#ifndef PROCESS_H_
    #define PROCESS_H_

    #include <stddef.h>

typedef struct process_s {
    int pid;
    char user[32];
    int priority;
    int nice;
    unsigned long virtual_mem;
    unsigned long resident_mem;
    unsigned long shared_mem;
    char state;
    float cpu_percent;
    float mem_percent;
    unsigned long total_time;
    unsigned long stime;
    unsigned long utime;
    char command[256];
} process_t;

typedef struct process_node_s {
    process_t proc;
    struct process_node_s *next;
} process_node_t;

typedef struct process_list_s {
    process_node_t *head;
    size_t size;
} process_list_t;

void process_list_clear(process_list_t *list);

#endif // !PROCESS_H_
