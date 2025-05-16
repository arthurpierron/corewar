/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** main.c
*/

#include "my.h"

static champion_t **allocate_champions(int count)
{
    champion_t **champions = malloc(sizeof(champion_t *) * count);

    if (!champions)
        return NULL;
    for (int i = 0; i < count; i++)
        champions[i] = NULL;
    return champions;
}

static int process_champion(vm_t *vm, champion_t **champions,
    char *arg, int index)
{
    champions[index] = load_champion(arg);
    if (!champions[index]) {
        free_all(vm, champions, index);
        return -1;
    }
    champions[index]->player_id = index + 1;
    return 0;
}

static champion_t **load_all_champions(char **av, int count, vm_t *vm)
{
    champion_t **champions = allocate_champions(count);
    int i = 1;
    int index = 0;

    if (!champions)
        return NULL;
    while (av[i]) {
        if (my_strcmp(av[i], "-dump") == 0) {
            i += 2;
            continue;
        }
        if (process_champion(vm, champions, av[i], index) == -1)
            return NULL;
        index++;
        i++;
    }
    return champions;
}

static void print_winner(vm_t *vm, champion_t **champions, int champion_count)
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

static int count_champions(int ac, char **av)
{
    int count = 0;
    int i = 1;

    while (i < ac) {
        if (av[i][0] == '-' && av[i + 1] && !is_number(av[i + 1])) {
            i += 2;
            continue;
        } else {
            count++;
        }
        i++;
    }
    return count;
}

// name : run_vm
// args : vm_t *vm, process_t *proc, int opcode
// use : run the virtual machine
static void run_vm(vm_t *vm)
{
    int cycle = 0;
    int cycle_to_die = CYCLE_TO_DIE;
    int cycle_since_check = 0;

    while (vm->processes) {
        if (vm->dump_cycle != -1 && cycle == vm->dump_cycle)
            dump_memory(vm);
        execute_all_processes(vm);
        cycle++;
        cycle_since_check++;
        if (cycle_since_check >= cycle_to_die) {
            check_lives_and_kill_dead(vm, &cycle_to_die);
            cycle_since_check = 0;
        }
    }
}

static int initialize_vm(vm_t **vm, int champ_count, char **av,
    champion_t ***champions)
{
    *vm = init_vm();
    if (!*vm)
        return 84;
    *champions = load_all_champions(av, champ_count, *vm);
    if (!*champions)
        return 84;
    (*vm)->champions = *champions;
    (*vm)->dump_cycle = get_dump_cycle(champ_count + 1, av);
    if ((*vm)->dump_cycle == -2) {
        mini_printf("Missing an argument after -dump\n");
        free_all(*vm, *champions, champ_count);
        return 84;
    }
    return 0;
}

static int setup_and_validate(int ac, char **av, vm_t **vm,
    champion_t ***champions)
{
    int champ_count = count_champions(ac, av);

    if (ac < 2 || champ_count < 2 || champ_count > MAX_PLAYERS) {
        mini_printf("Number of champions must be superior or equal at 2\n");
        return 84;
    }
    if (initialize_vm(vm, champ_count, av, champions) == 84)
        return 84;
    load_champions_in_memory(*vm, *champions, champ_count);
    return champ_count;
}

// name : main
// args : int ac, char **av
// use : main function of the corewar program
int main(int ac, char **av)
{
    vm_t *vm = NULL;
    champion_t **champions = NULL;
    int champ_count = setup_and_validate(ac, av, &vm, &champions);

    if (champ_count == 84)
        return 84;
    run_vm(vm);
    print_winner(vm, champions, champ_count);
    free_all(vm, champions, champ_count);
    return 0;
}
