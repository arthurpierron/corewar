/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** op_and.c
*/

#include "my.h"

int get_real_value(vm_t *vm, process_t *proc, int value, int type)
{
    int addr = 0;

    if (type == T_REG) {
        if (value < 1 || value > REG_NUMBER)
            return 0;
        return proc->registers[value - 1];
    }
    if (type == T_DIR)
        return value;
    if (type == T_IND) {
        addr = wrap_address(proc->pc + (value % IDX_MOD));
        return read_bytes(vm, addr, DIR_SIZE);
    }
    return 0;
}

int is_valid_reg_type_and_index(instruction_args_t *args)
{
    int reg = args->values[2];

    if (args->types[2] != T_REG)
        return 0;
    if (reg < 1 || reg > REG_NUMBER)
        return 0;
    return 1;
}

static void execute_and(vm_t *vm, process_t *proc, instruction_args_t *args)
{
    int reg_index = args->values[2];
    int val1 = get_real_value(vm, proc, args->values[0], args->types[0]);
    int val2 = get_real_value(vm, proc, args->values[1], args->types[1]);
    int result = val1 & val2;

    if (reg_index < 1 || reg_index > REG_NUMBER)
        return;
    proc->registers[reg_index - 1] = result;
    if (result == 0)
        proc->carry = 1;
    else
        proc->carry = 0;
}

// name : op_and
// args : vm_t *vm, process_t *proc, int opcode
// use : perform a bitwise AND operation on the first two arguments 
//       and store the result in the third argument
void op_and(vm_t *vm, process_t *proc, int opcode)
{
    instruction_args_t *args = fetch_args(vm, proc, opcode);

    if (args == NULL)
        return;
    if (is_valid_reg_type_and_index(args))
        execute_and(vm, proc, args);
    proc->pc = wrap_address(proc->pc + args->size + 1);
    if (args)
        free(args);
}
