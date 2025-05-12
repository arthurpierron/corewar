/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** execute_process.c
*/

#include "my.h"

const instruction_t INSTRUCTIONS[] = {
    {op_unimplemented}, {op_unimplemented},
    {op_unimplemented}, {op_unimplemented},
    {op_unimplemented}, {op_unimplemented},
    {op_unimplemented}, {op_unimplemented},
    {op_unimplemented}, {op_unimplemented},
    {op_unimplemented}, {op_unimplemented},
    {op_unimplemented}, {op_unimplemented},
    {op_unimplemented}, {op_unimplemented}
};

void op_unimplemented(vm_t *vm, process_t *proc)
{
    (void)vm;
    (void)proc;
}

const instruction_t *get_instruction_table(void)
{
    return INSTRUCTIONS;
}

static void execute_instruction(vm_t *vm, process_t *proc,
    unsigned char opcode)
{
    const instruction_t *table = NULL;

    if (opcode < 1 || opcode > 16)
        return;
    table = get_instruction_table();
    table[opcode - 1].handler(vm, proc);
}

static void update_process_cycles(process_t *proc,
    unsigned char opcode)
{
    if (opcode >= 1 && opcode <= 16) {
        proc->cycles_left = op_tab[opcode - 1].nbr_cycles;
    } else {
        proc->pc = (proc->pc + 1) % MEM_SIZE;
    }
}

static void process_instruction(vm_t *vm, process_t *proc,
    unsigned char opcode)
{
    proc->cycles_left--;
    if (proc->cycles_left == 0 && opcode >= 1 && opcode <= 16) {
        execute_instruction(vm, proc, opcode);
    }
}

void execute_all_processes(vm_t *vm)
{
    process_t *proc = vm->processes;
    unsigned char opcode = 0;

    while (proc) {
        opcode = vm->memory[proc->pc];
        if (proc->cycles_left == 0) {
            update_process_cycles(proc, opcode);
        } else {
            process_instruction(vm, proc, opcode);
        }
        proc = proc->next;
    }
}
