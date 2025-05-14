/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** op_live.c
*/

#include "my.h"

// name : op_live
// args : vm_t *vm, process_t *proc, int opcode
// use : check if the player is alive
void op_live(vm_t *vm, process_t *proc, int opcode)
{
    instruction_args_t *args = fetch_args(vm, proc, opcode);

    if (!args)
        return;
    proc->has_lived = 1;
    vm->live_calls++;
    vm->last_alive_player = proc->player_id;
    proc->pc = wrap_address(proc->pc + args->size + 1);
    if (args)
        free(args);
}
