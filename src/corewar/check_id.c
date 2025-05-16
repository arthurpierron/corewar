/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** check_id.c
*/

#include "my.h"

int is_id_used(champion_t **champions, int id)
{
    int nb = 1;

    for (int i = 0; champions[i]; i++) {
        if (champions[i]->player_id == id)
            nb++;
    }
    if (nb > 1)
        return 1;
    return 0;
}

int get_first_free_id(champion_t **champions)
{
    for (int id = 1; id <= MAX_PLAYERS; id++) {
        if (!is_id_used(champions, id))
            return id;
    }
    return -1;
}

int check_duplicate_id(vm_t *vm, int i)
{
    for (int j = i + 1; vm->prog_numbers[j]; j++)
        if (vm->prog_numbers[i] == vm->prog_numbers[j])
            return 1;
    return 0;
}

int is_duplicate_id(vm_t *vm)
{
    for (int i = 0; vm->prog_numbers[i + 1]; i++)
        if (check_duplicate_id(vm, i))
            return 1;
    return 0;
}
