/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** op_aff.c
*/

#include "my.h"
#include "op.h"
#include <unistd.h>

// name : op_aff
// args : vm_t *vm, process_t *proc, int opcode
// use : print the value of the first register as a character
void op_aff(vm_t *vm, process_t *proc, int opcode)
{
    instruction_args_t *args = fetch_args(vm, proc, opcode);
    unsigned char c = 0;

    (void)vm;
    if (!args || args->types[0] != T_REG) {
        if (args)
            free(args);
        return;
    }
    c = proc->registers[args->values[0] - 1] % 256;
    write(1, &c, 1);
    proc->pc = wrap_address(proc->pc + 1 + args->size);
    if (args)
        free(args);
}
