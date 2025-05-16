/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** free.c
*/

#include "my.h"

static void free_processes(process_t *head)
{
    process_t *tmp = NULL;

    while (head) {
        if (head->next != NULL)
            tmp = head->next;
        else
            tmp = NULL;
        free(head);
        head = tmp;
    }
}

void free_all(vm_t *vm, champion_t **champions, int count)
{
    int i = 0;

    while (i < count) {
        free_champion(champions[i]);
        i++;
    }
    free(champions);
    if (vm) {
        if (vm->load_adresses)
            free(vm->load_adresses);
        if (vm->prog_numbers)
            free(vm->prog_numbers);
        free_processes(vm->processes);
        free(vm);
    }
}
