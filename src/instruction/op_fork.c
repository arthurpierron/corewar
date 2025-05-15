/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** op_fork.c
*/

#include "my.h"

int check_arguments(instruction_args_t *args)
{
    if (!args)
        return 1;
    if (args->types[0] != T_DIR)
        return 1;
    return 0;
}

static process_t *init_fork_process(vm_t *vm, process_t *proc, int offset)
{
    int new_pc = wrap_address(proc->pc + (offset % IDX_MOD));
    process_t *new_proc = create_process(new_pc, proc->player_id);

    if (!new_proc)
        return NULL;
    for (int i = 0; i < REG_NUMBER; i++)
        new_proc->registers[i] = proc->registers[i];
    new_proc->carry = proc->carry;
    new_proc->pc = new_pc;
    new_proc->next = vm->processes;
    return new_proc;
}

// name : op_fork
// args : vm_t *vm, process_t *proc, int opcode
// use : create a new process at the address given by the first argument
//       and copy the state of the current process to the new one
void op_fork(vm_t *vm, process_t *proc, int opcode)
{
    instruction_args_t *args = fetch_args(vm, proc, opcode);
    process_t *new_proc = NULL;

    if (check_arguments(args)) {
        if (args)
            free(args);
        return;
    }
    new_proc = init_fork_process(vm, proc, args->values[0]);
    if (new_proc) {
        new_proc->cycles_left = 0;
        new_proc->has_lived = proc->has_lived;
        new_proc->next = vm->processes;
        vm->processes = new_proc;
    }
    proc->pc = wrap_address(proc->pc + 1 + args->size);
    if (args)
        free(args);
}
