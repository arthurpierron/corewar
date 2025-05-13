/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** execute_process.c
*/

#include "my.h"

const instruction_t INSTRUCTIONS[] = {
    {op_unimplemented}, {op_ld},
    {op_unimplemented}, {op_unimplemented},
    {op_unimplemented}, {op_unimplemented},
    {op_unimplemented}, {op_unimplemented},
    {op_unimplemented}, {op_unimplemented},
    {op_unimplemented}, {op_unimplemented},
    {op_unimplemented}, {op_unimplemented},
    {op_unimplemented}, {op_unimplemented}
};

void op_unimplemented(vm_t *vm, process_t *proc,
    int opcode)
{
    instruction_args_t *args = fetch_args(vm, proc, opcode);

    (void)vm;
    (void)proc;
    (void)opcode;
    proc->pc = wrap_address(proc->pc + args->size + 1);
}

static void execute_instruction(vm_t *vm, process_t *proc,
    int opcode)
{
    if (opcode < 1 || opcode > 16)
        return;
    INSTRUCTIONS[opcode - 1].handler(vm, proc, opcode);
}

static void update_process_cycles(process_t *proc,
    unsigned char opcode)
{
    if (opcode >= 1 && opcode <= 16)
        proc->cycles_left = op_tab[opcode - 1].nbr_cycles;
    else
        proc->pc = (proc->pc + 1) % MEM_SIZE;
}

static void process_instruction(vm_t *vm, process_t *proc,
    int opcode)
{
    proc->cycles_left--;
    if (proc->cycles_left == 0 && opcode >= 1 && opcode <= 16)
        execute_instruction(vm, proc, opcode);
}

int wrap_address(int addr)
{
    addr %= MEM_SIZE;
    if (addr < 0)
        addr += MEM_SIZE;
    return addr;
}

void print_instruction_name(unsigned char opcode)
{
    if (opcode >= 1 && opcode <= 16) {
        write(1, "Instruction : ", 14);
        write(1, op_tab[opcode - 1].mnemonique,
            my_strlen(op_tab[opcode - 1].mnemonique));
        write(1, "\n", 1);
    }
}

void execute_all_processes(vm_t *vm)
{
    process_t *proc = vm->processes;
    unsigned char opcode = 0;

    while (proc) {
        opcode = vm->memory[proc->pc];
        if (proc->cycles_left == 0) {
            print_instruction_name(opcode);
            update_process_cycles(proc, opcode);
        } else
            process_instruction(vm, proc, opcode);
        proc = proc->next;
    }
}
