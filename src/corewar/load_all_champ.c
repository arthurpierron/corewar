/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** hadle_flags.c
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
    return 2;
}

static int handle_a_option(vm_t *vm, champion_t **champs, char **av, int i)
{
    int index = 0;
    int addr = 0;

    addr = my_getnbr(av[i + 1]) % MEM_SIZE;
    while (champs[index])
        index++;
    vm->load_adresses[index] = addr;
    return 2;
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
    return 0;
}

static int process_auto_option(vm_t *vm, champion_t **champ, char **av, int *i)
{
    int offset = handle_auto_option(vm, champ, av, *i);

    if (offset != -1)
        *i += offset;
    return offset;
}

champion_t **load_all_champions(char **av, int count, vm_t *vm)
{
    champion_t **champs = allocate_champions(count);
    int i = 1;

    if (!champs)
        return NULL;
    while (av[i]) {
        if (process_dump_option(av, &i))
            continue;
        if (process_n_option(vm, champs, av, &i) == -1)
            return NULL;
        if (process_a_option(vm, champs, av, &i) == -1)
            return NULL;
        if (process_auto_option(vm, champs, av, &i) == -1)
            return NULL;
    }
    return champs;
}
