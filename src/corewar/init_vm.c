/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** init_vm.c
*/

#include "my.h"

// name : init_vm
// args : void
// use : initialize the virtual machine
vm_t *init_vm(int champ_count)
{
    vm_t *vm = malloc(sizeof(vm_t));

    if (!vm)
        return NULL;
    for (int i = 0; i < MEM_SIZE; i++)
        vm->memory[i] = 0;
    vm->processes = NULL;
    vm->last_alive_player = 0;
    vm->live_calls = 0;
    vm->champions = NULL;
    vm->dump_cycle = -1;
    vm->load_adresses = malloc(sizeof(int) * champ_count);
    for (int i = 0; i < champ_count; i++)
        vm->load_adresses[i] = -1;
    vm->prog_numbers = malloc(sizeof(int) * champ_count);
    for (int i = 0; i < champ_count; i++)
        vm->prog_numbers[i] = -1;
    return vm;
}

void free_vm(vm_t *vm)
{
    if (vm)
        free(vm);
}
