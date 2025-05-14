/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** op_st.c
*/

#include "my.h"
#include "op.h"

int check_error(instruction_args_t *args, process_t *proc)
{
    if (!args || args->types[0] != T_REG) {
        if (args)
            free(args);
        proc->pc = wrap_address(proc->pc + 1);
        return 1;
    }
    return 0;
}

void update_mem(vm_t *vm, instruction_args_t *args, process_t *proc, int value)
{
    int reg_to = 0;
    int address = 0;

    if (args->types[1] == T_REG) {
        reg_to = args->values[1] - 1;
        proc->registers[reg_to] = value;
    } else {
        address = wrap_address(proc->pc + (args->values[1] % IDX_MOD));
        for (int i = 0; i < REG_SIZE; i++) {
            vm->memory[(address + REG_SIZE - 1 - i) % MEM_SIZE] =
            (value >> (8 * i)) & 0xFF;
        }
    }
}

// name : op_st
// args : vm_t *vm, process_t *proc, int opcode
// use : store the value of the first register into the second
void op_st(vm_t *vm, process_t *proc, int opcode)
{
    instruction_args_t *args = fetch_args(vm, proc, opcode);
    int reg_from = 0;
    int value = 0;

    if (check_error(args, proc))
        return;
    reg_from = args->values[0];
    value = proc->registers[reg_from - 1];
    update_mem(vm, args, proc, value);
    proc->pc = wrap_address(proc->pc + args->size + 1);
    if (args)
        free(args);
}
