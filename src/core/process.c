/*
** EPITECH PROJECT, 2026
** process.c
** File description:
** process handling
*/

#include "../../include/core/process.h"
#include <stdlib.h>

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

int process_list_build(process_list_t *list);

int process_list_refresh(process_list_t *list);
