/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** hadle_flags.c
*/

#include "my.h"


static int process_champion(vm_t *vm, champion_t **champions, char *arg)
{
    int index = 0;
    int id = 0;

    while (champions[index])
        index++;
    id = vm->prog_numbers[index];
    if (id < 1 || is_id_used(champions, id))
        id = get_first_free_id(champions);
    champions[index] = load_champion(arg);
    if (!champions[index]) {
        mini_printf("Failed to load champion %s\n", arg);
        free_all(vm, champions, index);
        return -1;
    }
    champions[index]->load_address = vm->load_adresses[index];
    champions[index]->player_id = id;
    return 0;
}

static int handle_n_option(vm_t *vm, champion_t **champs, char **av, int i)
{
    int id = my_getnbr(av[i + 1]);
    int index = 0;

    while (champs[index])
        index++;
    if (is_id_used(champs, id))
        id = get_first_free_id(champs);
    vm->prog_numbers[index] = id;
    return 1;
}

static int handle_a_option(vm_t *vm, champion_t **champs, char **av, int i)
{
    int index = 0;
    int addr = 0;

    addr = my_getnbr(av[i + 1]) % MEM_SIZE;
    while (champs[index])
        index++;
    vm->load_adresses[index] = addr;
    return 1;
}

static int handle_auto_option(vm_t *vm, champion_t **champs, char **av, int i)
{
    int index = 0;

    while (champs[index])
        index++;
    if (process_champion(vm, champs, av[i]) == -1)
        return -1;
    return 1;
}

static int process_dump_option(char **av, int *i)
{
    if (my_strcmp(av[*i], "-dump") == 0 && av[*i + 1]) {
        *i += 2;
        return 1;
    }
    return 0;
}

static int process_n_option(vm_t *vm, champion_t **champs, char **av, int *i)
{
    int offset = 0;

    if (my_strcmp(av[*i], "-n") == 0 && av[*i + 1]
    && av[*i + 2] && !is_number(av[*i + 1])) {
        offset = handle_n_option(vm, champs, av, *i);
        *i += offset;
        return offset;
    }
    return 0;
}

static int process_a_option(vm_t *vm, champion_t **champs, char **av, int *i)
{
    int offset = 0;

    if (my_strcmp(av[*i], "-a") == 0 && av[*i + 1]
    && av[*i + 2] && !is_number(av[*i + 1])) {
        offset = handle_a_option(vm, champs, av, *i);
        *i += offset;
        return offset;
    }
    if (is_number(av[*i + 1]))
        return -1;
    return 0;
}

static int process_auto_option(vm_t *vm, champion_t **champ, char **av, int *i)
{
    int offset = handle_auto_option(vm, champ, av, *i);

    if (offset != -1)
        *i += offset;
    return offset;
}

static int process_options_and_champion(vm_t *vm, champion_t **champs,
    char **av, int *i)
{
    if (my_strcmp(av[*i], "-dump") == 0 || my_strcmp(av[*i], "-a") == 0
    || my_strcmp(av[*i], "-n") == 0 || !is_number(av[*i])) {
        if (process_dump_option(av, i))
            return 1;
        if (process_a_option(vm, champs, av, i) == -1)
            return -1;
        if (process_n_option(vm, champs, av, i) == -1)
            return -1;
        if (!is_number(av[*i]) && my_getnbr(av[*i]) < 1)
            return -1;
        if (!is_number(av[*i]))
            (*i)++;
        return 1;
    } else {
        return process_auto_option(vm, champs, av, i);
    }
    return 0;
}

champion_t **load_all_champions(char **av, int count, vm_t *vm)
{
    champion_t **champs = allocate_champions(count);
    int i = 1;
    int result = 0;

    if (!champs)
        return NULL;
    while (av[i]) {
        result = process_options_and_champion(vm, champs, av, &i);
        if (result == -1)
            return NULL;
    }
    return champs;
}
