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

static int is_id_used(champion_t **champions, int count, int id)
{
    for (int i = 0; i < count; i++) {
        if (champions[i] && champions[i]->player_id == id)
        return 1;
    }
    return 0;
}

static int get_first_free_id(champion_t **champions, int count)
{
    for (int id = 1; id <= MAX_PLAYERS; id++) {
        if (!is_id_used(champions, count, id))
            return id;
    }
    return -1;
}

static int check_duplicate_id(vm_t *vm, int i)
{
    for (int j = i + 1; vm->prog_numbers[j]; j++)
        if (vm->prog_numbers[i] == vm->prog_numbers[j])
            return 1;
    return 0;
}

static int is_duplicate_id(vm_t *vm)
{
    for (int i = 0; vm->prog_numbers[i + 1]; i++)
        if (check_duplicate_id(vm, i))
            return 1;
    return 0;
}

static int handle_n_option(vm_t *vm, champion_t **champs, char **av, int i)
{
    int id = my_getnbr(av[i + 1]);
    int index = 0;

    while (champs[index])
        index++;

    if (id < 1 || id > MAX_PLAYERS || is_id_used(champs, index, id)) {
        // Si l'ID est invalide ou déjà pris, on remplace par un ID libre
        id = get_first_free_id(champs, MAX_PLAYERS);
        if (id == -1) {
            mini_printf("No available player ID\n");
            return -1;
        }
    }
    vm->prog_numbers[index] = id;
    return 2;
}

static int process_champion(vm_t *vm, champion_t **champions, char *arg)
{
    int index = 0;
    int id = 0;

    while (champions[index])
        index++;

    id = vm->prog_numbers[index]; // <- on récupère le bon ID ici

    champions[index] = load_champion(arg);
    if (!champions[index]) {
        free_all(vm, champions, index);
        return -1;
    }
    champions[index]->load_address = vm->load_adresses[index];
    champions[index]->player_id = id; // <- on applique l'ID ici

    return 0;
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
    int id = 0;

    while (champs[index])
        index++;
    if (process_champion(vm, champs, av[i]) == -1)
        return -1;
    return 1;
}

champion_t **load_all_champions(char **av, int count, vm_t *vm)
{
    champion_t **champs = allocate_champions(count);
    int i = 1;
    int offset = 0;

    if (!champs)
        return NULL;
    while (av[i]) {
        if (my_strcmp(av[i], "-dump") == 0 && av[i + 1]) {
            i += 2;
            continue;
        }
        if (my_strcmp(av[i], "-n") == 0 && av[i + 1] && av[i + 2] && !is_number(av[i + 1]))
            offset = handle_n_option(vm, champs, av, i);
        else if (my_strcmp(av[i], "-a") == 0 && av[i + 1] && av[i + 2] && !is_number(av[i + 1]))
            offset = handle_a_option(vm, champs, av, i);
        else
            offset = handle_auto_option(vm, champs, av, i);
        if (offset == -1)
            return NULL;
        i += offset;
    }
    return champs;
}
