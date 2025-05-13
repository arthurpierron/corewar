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
    (void)vm;
    (void)proc;
    (void)opcode;
    proc->pc = (proc->pc + 1) % MEM_SIZE; 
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

void print_instruction_name(unsigned char opcode)
{
    // Ne pas imprimer si l'opcode est 0
    if (opcode == 0) {
        return;
    }

    if (opcode < 1 || opcode > 16) {
        printf("Opcode invalide : %d\n", opcode);
        return;
    }

    printf("Instruction : %s\n", op_tab[opcode - 1].mnemonique);
}


int wrap_address(int addr) {
    addr %= MEM_SIZE;
    return (addr < 0) ? addr + MEM_SIZE : addr;
}

void execute_all_processes(vm_t *vm)
{
    process_t *proc = vm->processes;
    unsigned char opcode = 0;

    while (proc) {
        if (!vm) {
            fprintf(stderr, "Erreur : vm est NULL\n");
            return;
        }
        if (proc->pc < 0 || proc->pc >= MEM_SIZE) {
            fprintf(stderr, "Erreur : proc->pc (%d) est hors limites\n", proc->pc);
            return;
        }
        opcode = vm->memory[proc->pc];
        if (proc->cycles_left == 0) {
            print_instruction_name(opcode);
            update_process_cycles(proc, opcode);
        } else
            process_instruction(vm, proc, opcode);
        proc = proc->next;
    }
}
