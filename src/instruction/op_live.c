/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** op_live.c
*/

#include "my.h"

void op_live(vm_t *vm, process_t *proc, int opcode)
{
    instruction_args_t *args = fetch_args(vm, proc, opcode);
    int player_id = 0;

    if (!args)
        return;
    player_id = args->values[0];
    if (player_id < 1) {
        return;
    }
    proc->has_lived = 1;
    vm->live_calls++;
    vm->last_alive_player = player_id;
    proc->pc = wrap_address(proc->pc + args->size + 1);
}