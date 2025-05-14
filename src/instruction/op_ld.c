/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** op_ld.c
*/
#include "my.h"
#include "op.h"

int check_args(instruction_args_t *args)
{
    if (!args)
        return 1;
    if (args->types[0] != T_DIR && args->types[0] != T_IND)
        return 1;
    if (args->types[1] != T_REG || args->values[1] < 1 ||
        args->values[1] > REG_NUMBER)
        return 1;
    return 0;
}

void update_proc(process_t *proc, int value, int reg, instruction_args_t *args)
{
    reg = args->values[1];
    proc->registers[reg - 1] = value;
    if (value == 0)
        proc->carry = 1;
    else
        proc->carry = 0;
    proc->pc = wrap_address(proc->pc + args->size + 1);
    if (args)
        free(args);
}

// name : op_ld
// args : vm_t *vm, process_t *proc, int opcode
// use : load the first parameter into a the second
void op_ld(vm_t *vm, process_t *proc, int opcode)
{
    instruction_args_t *args = fetch_args(vm, proc, opcode);
    int value = 0;
    int addr = 0;
    int reg = 0;

    if (check_args(args)) {
        if (args)
            free(args);
        return;
    }
    if (args->types[0] == T_DIR) {
        value = args->values[0];
    } else {
        addr = (proc->pc + (args->values[0] % IDX_MOD)) % MEM_SIZE;
        if (addr < 0)
            addr += MEM_SIZE;
        value = read_bytes(vm, addr, REG_SIZE);
    }
    update_proc(proc, value, reg, args);
}
