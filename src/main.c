/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** main.c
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

static void free_all(vm_t *vm, champion_t **champions, int count)
{
    int i = 0;

    while (i < count) {
        free_champion(champions[i]);
        i++;
    }
    free(champions);
    if (vm) {
        free_processes(vm->processes);
        free(vm);
    }
}

static champion_t **load_all_champions(char **av, int count, vm_t *vm)
{
    champion_t **champions = malloc(sizeof(champion_t *) * count);
    int i = 0;

    if (!champions)
        return NULL;
    while (i < count) {
        champions[i] = load_champion(av[i + 1]);
        if (!champions[i]) {
            free_all(vm, champions, i);
            return NULL;
        }
        champions[i]->player_id = i + 1;
        i++;
    }
    return champions;
}

void print_winner(vm_t *vm, champion_t **champions, int champion_count)
{
    for (int i = 0; i < champion_count; i++) {
        if (champions[i]->player_id == vm->last_alive_player) {
            mini_printf("The player %d(%s)has won.\n",
                champions[i]->player_id,
                champions[i]->header.prog_name);
            return;
        }
    }
    mini_printf("No winner could be determined.\n");
}

// name : run_vm
// args : vm_t *vm, process_t *proc, int opcode
// use : run the virtual machine
void run_vm(vm_t *vm)
{
    int cycle = 0;
    int cycle_to_die = CYCLE_TO_DIE;
    int cycle_since_check = 0;

    while (vm->processes) {
        execute_all_processes(vm);
        cycle++;
        cycle_since_check++;
        if (cycle_since_check >= cycle_to_die) {
            check_lives_and_kill_dead(vm, &cycle_to_die);
            cycle_since_check = 0;
        }
    }
}

// name : main
// args : int ac, char **av
// use : main function of the corewar program
int main(int ac, char **av)
{
    vm_t *vm = NULL;
    champion_t **champions = NULL;

    if (ac < 2)
        return 84;
    vm = init_vm();
    if (!vm)
        return 84;
    champions = load_all_champions(av, ac - 1, vm);
    if (!champions)
        return 84;
    vm->champions = champions;
    load_champions_in_memory(vm, champions, ac - 1);
    run_vm(vm);
    print_winner(vm, champions, ac - 1);
    free_all(vm, champions, ac - 1);
    return 0;
}
