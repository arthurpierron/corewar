/*
** EPITECH PROJECT, 2024
** my.h
** File description:
** header file task02
*/

#ifndef MY_H
    #define MY_H

    #include <stdlib.h>
    #include <string.h>
    #include <stdio.h>
    #include <fcntl.h>
    #include <unistd.h>
    #include "op.h"


typedef struct process_s {
    int pc;
    int registers[REG_NUMBER];
    int carry;
    int cycles_left;
    int player_id;
    struct process_s *next;
} process_t;

typedef struct s_vm {
    unsigned char memory[MEM_SIZE];
    process_t *processes;
} vm_t;

typedef struct s_champion {
    header_t header;
    unsigned char *code;
} champion_t;

typedef struct fetch_ctx_s {
    vm_t *vm;
    instruction_args_t *args;
    int pc;
    int opcode;
} fetch_ctx_t;

champion_t *load_champion(const char *filepath);
void free_champion(champion_t *champ);
vm_t *init_vm(void);
void free_vm(vm_t *vm);
void load_champions_in_memory(vm_t *vm, champion_t **champions, int count);
void init_instruction_args(instruction_args_t *args);

#endif /* MY_H */
