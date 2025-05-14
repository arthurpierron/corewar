/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** op_sub.c
*/

#include "my.h"
#include "op.h"

static int check_arg(instruction_args_t *args)
{
    if (!args)
        return 1;
    if (args->types[0] != T_REG || args->types[1] != T_REG ||
        args->types[2] != T_REG)
        return 1;
    return 0;
}

// name : op_sub
// args : vm_t *vm, process_t *proc, int opcode
// use : subtract the first two registers and
//       store the result in the third register
void op_sub(vm_t *vm, process_t *proc, int opcode)
{
    instruction_args_t *args = fetch_args(vm, proc, opcode);
    int reg1 = 0;
    int reg2 = 0;
    int reg_dest = 0;
    int sum = 0;

    (void)vm;
    if (check_arg(args)) {
        if (args)
            free(args);
        proc->pc = wrap_address(proc->pc + 1);
        return;
    }
    reg1 = args->values[0] - 1;
    reg2 = args->values[1] - 1;
    reg_dest = args->values[2];
    sum = proc->registers[reg1] - proc->registers[reg2];
    update_proce(proc, reg_dest, sum, args);
    if (args)
        free(args);
}
