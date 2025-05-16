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

static int process_champion(vm_t *vm, champion_t **champions,
    char *arg, int player_id)
{
    int index = 0;

    while (champions[index])
        index++;
    champions[index] = load_champion(arg);
    if (!champions[index]) {
        free_all(vm, champions, index);
        return -1;
    }
    champions[index]->player_id = player_id;
    return 0;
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

static int is_duplicate_id(champion_t **champs, int size, int id)
{
    for (int i = 0; i < size; i++) {
        if (champs[i] && champs[i]->player_id == id)
            return 1;
    }
    return 0;
}

static int handle_n_option(vm_t *vm, champion_t **champs, char **av, int i)
{
    int id = my_getnbr(av[i + 1]);
    int index = 0;

    while (champs[index])
        index++;
    if (id < 1 || is_duplicate_id(champs, index, id)) {
        mini_printf("Invalid or duplicate player ID: %d\n", id);
        free_all(vm, champs, index);
        return -1;
    }
    if (process_champion(vm, champs, av[i + 2], id) == -1)
        return -1;
    return 3;
}

static int handle_auto_option(vm_t *vm, champion_t **champs, char **av, int i)
{
    int index = 0;
    int id = 0;

    while (champs[index])
        index++;
    id = get_first_free_id(champs, index);
    if (id == -1) {
        mini_printf("No available player ID\n");
        free_all(vm, champs, index);
        return -1;
    }
    if (process_champion(vm, champs, av[i], id) == -1)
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
        if (my_strcmp(av[i], "-n") == 0 && av[i + 1] && av[i + 2])
            offset = handle_n_option(vm, champs, av, i);
        else
            offset = handle_auto_option(vm, champs, av, i);
        if (offset == -1)
            return NULL;
        i += offset;
    }
    return champs;
}
