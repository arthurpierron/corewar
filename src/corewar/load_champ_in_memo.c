/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** load_champ_in_memo.c
*/

#include "my.h"

process_t *create_process(int pc, int player_id)
{
    process_t *p = malloc(sizeof(process_t));
    int i = 0;

    if (!p)
        return NULL;
    p->pc = pc;
    p->carry = 0;
    p->cycles_left = 0;
    p->player_id = player_id;
    p->has_lived = 0;
    p->next = NULL;
    while (i < REG_NUMBER) {
        p->registers[i] = 0;
        i++;
    }
    p->registers[0] = player_id;
    return p;
}

void load_champions_in_memory(vm_t *vm, champion_t **champions, int count)
{
    int i = 0;
    int j = 0;
    int addr = 0;
    process_t *new_process = NULL;

    while (i < count) {
        if (champions[i]->load_address != -1)
            addr = champions[i]->load_address;
        else
            addr = (MEM_SIZE / count) * i;
        printf("Loading champion %d at address %d\n",
            champions[i]->player_id, addr);
        j = 0;
        while (j < champions[i]->header.prog_size) {
            vm->memory[(addr + j) % MEM_SIZE] = champions[i]->code[j];
            j++;
        }
        new_process = create_process(addr, i + 1);
        if (!new_process)
            return;
        new_process->next = vm->processes;
        vm->processes = new_process;
        i++;
    }
}
