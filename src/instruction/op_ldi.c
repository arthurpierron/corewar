/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** op_ldi.c
*/

#include "my.h"
#include "op.h"

int get_value(process_t *proc, instruction_args_t *args, int index)
{
    if (args->types[index] == T_REG)
        return proc->registers[args->values[index] - 1];
    return args->values[index];
}

int calculate_intermediate_address(vm_t *vm, process_t *proc,
    int val1, int val2)
{
    int address = wrap_address(proc->pc + val1);
    int s = read_bytes(vm, address, IND_SIZE) + val2;

    return wrap_address(proc->pc + s);
}

void update_process_state(process_t *proc,
    instruction_args_t *args, int value)
{
    proc->registers[args->values[2] - 1] = value;
    proc->carry = (value == 0);
    proc->pc = wrap_address(proc->pc + args->size + 1);
}

// name : op_ldi
// args : vm_t *vm, process_t *proc, int opcode
// use : load the first two parameters into the third
void op_ldi(vm_t *vm, process_t *proc, int opcode)
{
    instruction_args_t *args = fetch_args(vm, proc, opcode);
    int val1 = 0;
    int val2 = 0;
    int final_address = 0;
    int value = 0;

    if (!args || args->types[2] != T_REG) {
        if (args)
            free(args);
        proc->pc = wrap_address(proc->pc + 1);
        return;
    }
    val1 = get_value(proc, args, 0);
    val2 = get_value(proc, args, 1);
    final_address = calculate_intermediate_address(vm, proc, val1, val2);
    value = read_bytes(vm, final_address, REG_SIZE);
    update_process_state(proc, args, value);
    if (args)
        free(args);
}
