/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** op_sti.c
*/

#include "my.h"
#include "op.h"

static int calculate_offset(process_t *proc, instruction_args_t *args,
    int index)
{
    if (args->types[index] == T_REG)
        return proc->registers[args->values[index] - 1];
    return args->values[index];
}

static int calculate_address(process_t *proc, int offset1, int offset2)
{
    return wrap_address(proc->pc + ((offset1 + offset2) % IDX_MOD));
}

static void write_to_memory(vm_t *vm, int address, int value)
{
    for (int i = 0; i < REG_SIZE; i++)
        vm->memory[(address + REG_SIZE - 1 - i) % MEM_SIZE] =
        (value >> (8 * i)) & 0xFF;
}

// name : op_sti
// args : vm_t *vm, process_t *proc, int opcode
// use : write the value of the first register into the address
//       calculated by the second and third arguments
void op_sti(vm_t *vm, process_t *proc, int opcode)
{
    instruction_args_t *args = fetch_args(vm, proc, opcode);
    int value;
    int offset1;
    int offset2;
    int address;

    if (!args || args->types[0] != T_REG) {
        if (args)
            free(args);
        return;
    }
    value = proc->registers[args->values[0] - 1];
    offset1 = calculate_offset(proc, args, 1);
    offset2 = calculate_offset(proc, args, 2);
    address = calculate_address(proc, offset1, offset2);
    write_to_memory(vm, address, value);
    proc->pc = wrap_address(proc->pc + args->size + 1);
    if (args)
        free(args);
}
