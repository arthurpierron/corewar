/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** op_lld.c
*/

#include "my.h"
#include "op.h"

// name : op_lld
// args : vm_t *vm, process_t *proc, int opcode
// use : load the first parameter into a the second
void op_lld(vm_t *vm, process_t *proc, int opcode)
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
        addr = (proc->pc + args->values[0]) % MEM_SIZE;
        if (addr < 0)
            addr += MEM_SIZE;
        value = read_bytes(vm, addr, REG_SIZE);
    }
    update_proc(proc, value, reg, args);
}
