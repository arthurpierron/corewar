/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** live_and_dead.c
*/

#include "my.h"

champion_t **allocate_champions(int count)
{
    champion_t **champions = malloc(sizeof(champion_t *) * count);

    if (!champions)
        return NULL;
    for (int i = 0; i < count; i++)
        champions[i] = NULL;
    return champions;
}

static void remove_dead_process(vm_t *vm, process_t **prev, process_t **curr)
{
    process_t *next = (*curr)->next;

    if (*prev)
        (*prev)->next = next;
    else
        vm->processes = next;
    free(*curr);
    *curr = next;
}

static void handle_process_liveness(vm_t *vm, process_t **prev,
    process_t **curr)
{
    if (!(*curr)->has_lived) {
        remove_dead_process(vm, prev, curr);
    } else {
        (*curr)->has_lived = 0;
        *prev = *curr;
        *curr = (*curr)->next;
    }
}

static void adjust_cycle_to_die(int *cycle_to_die)
{
    *cycle_to_die -= CYCLE_DELTA;
    if (*cycle_to_die < 0)
        *cycle_to_die = 0;
}

// name : check_lives_and_kill_dead
// args : vm_t *vm, int *cycle_to_die
// use : check the liveness of processes and adjust the cycle to die
void check_lives_and_kill_dead(vm_t *vm, int *cycle_to_die)
{
    process_t *prev = NULL;
    process_t *curr = vm->processes;

    while (curr)
        handle_process_liveness(vm, &prev, &curr);
    if (vm->live_calls >= NBR_LIVE) {
        adjust_cycle_to_die(cycle_to_die);
        vm->live_calls = 0;
    }
}
