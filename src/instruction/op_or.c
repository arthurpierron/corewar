/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** op_or.c
*/

#include "my.h"

static void execute_or(vm_t *vm, process_t *proc, instruction_args_t *args)
{
    int reg_index = args->values[2];
    int val1 = get_real_value(vm, proc, args->values[0], args->types[0]);
    int val2 = get_real_value(vm, proc, args->values[1], args->types[1]);
    int result = val1 | val2;

    if (reg_index < 1 || reg_index > REG_NUMBER)
        return;
    proc->registers[reg_index - 1] = result;
    if (result == 0)
        proc->carry = 1;
    else
        proc->carry = 0;
}

// name : op_or
// args : vm_t *vm, process_t *proc, int opcode
// use : perform a bitwise OR operation on the first two arguments
//       and store the result in the third argument
void op_or(vm_t *vm, process_t *proc, int opcode)
{
    instruction_args_t *args = fetch_args(vm, proc, opcode);

    if (args == NULL)
        return;
    if (is_valid_reg_type_and_index(args))
        execute_or(vm, proc, args);
    proc->pc = wrap_address(proc->pc + args->size + 1);
    if (args)
        free(args);
}
