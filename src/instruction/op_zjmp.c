/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** op_zjmp.c
*/

#include "my.h"
#include "op.h"

// name : op_zjmp
// args : vm_t *vm, process_t *proc, int opcode
// use : jump to the address given by the first argument
//       if the carry is set to 1
void op_zjmp(vm_t *vm, process_t *proc, int opcode)
{
    instruction_args_t *args = fetch_args(vm, proc, opcode);
    int jump = 0;

    (void)vm;
    if (!args || args->types[0] != T_DIR) {
        if (args)
            free(args);
        proc->pc = wrap_address(proc->pc + 1 + args->size);
        return;
    }
    if (proc->carry == 1) {
        jump = args->values[0] % IDX_MOD;
        if (jump != 0)
            proc->pc = wrap_address(proc->pc + jump);
        else
            proc->pc = wrap_address(proc->pc + 1 + args->size);
    } else
        proc->pc = wrap_address(proc->pc + 1 + args->size);
    if (args)
        free(args);
}
