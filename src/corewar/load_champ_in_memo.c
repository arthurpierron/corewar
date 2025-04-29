/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** load_champ_in_memo.c
*/

#include "my.h"

void load_champions_in_memory(vm_t *vm, champion_t **champions, int count)
{
    int i = 0;
    int j = 0;
    int addr = 0;

    while (i < count) {
        addr = (MEM_SIZE / count) * i;
        j = 0;
        while (j < champions[i]->header.prog_size) {
            vm->memory[(addr + j) % MEM_SIZE] = champions[i]->code[j];
            j++;
        }
        i++;
    }
}
