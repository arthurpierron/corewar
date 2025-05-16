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
    #define MAX_PLAYERS 4


typedef struct process_s {
    int pc;
    int registers[REG_NUMBER];
    int carry;
    int cycles_left;
    int player_id;
    int has_lived;
    struct process_s *next;
} process_t;

typedef struct champion_s {
    header_t header;
    unsigned char *code;
    int player_id;
    int load_address;
} champion_t;

typedef struct vm_s {
    unsigned char memory[MEM_SIZE];
    process_t *processes;
    int live_calls;
    int last_alive_player;
    champion_t **champions;
    int dump_cycle;
    int *load_adresses;
    int *prog_numbers;
} vm_t;


typedef struct fetch_ctx_s {
    vm_t *vm;
    instruction_args_t *args;
    int pc;
    int opcode;
} fetch_ctx_t;

typedef struct {
    int dump_cycle;
    int has_dump;
    int count;

    char *files[MAX_PLAYERS];
    int prog_numbers[MAX_PLAYERS];
    int load_addresses[MAX_PLAYERS];
} parsed_args_t;

typedef void (*instruction_handler_t)(vm_t *vm, process_t *proc, int opcode);

typedef struct {
    instruction_handler_t handler;
} instruction_t;

const instruction_t *get_instruction_table(void);

champion_t *load_champion(const char *filepath);
void free_champion(champion_t *champ);
vm_t *init_vm(int champ_count);
void free_vm(vm_t *vm);
void load_champions_in_memory(vm_t *vm, champion_t **champions, int count);
void init_instruction_args(instruction_args_t *args);
void execute_all_processes(vm_t *vm);
void check_lives_and_kill_dead(vm_t *vm, int *cycle_to_die);
instruction_args_t *fetch_args(vm_t *vm, process_t *proc, int opcode);
void op_ld(vm_t *vm, process_t *proc, int opcode);
int read_bytes(vm_t *vm, int pos, int size);
int wrap_address(int addr);
int my_strlen(const char *str);
void set_arg_type_and_value(fetch_ctx_t *ctx, int i, int type);
int get_arg_size(int type, int opcode);
void op_st(vm_t *vm, process_t *proc, int opcode);
void op_live(vm_t *vm, process_t *proc, int opcode);
void op_add(vm_t *vm, process_t *proc, int opcode);
int my_put_nbr(int nb);
void my_putchar(char c);
int mini_printf(const char *format, ...);
int my_putstr(char const *str);
void op_and(vm_t *vm, process_t *proc, int opcode);
void op_sub(vm_t *vm, process_t *proc, int opcode);
void update_proce(process_t *proc, int reg_dest, int sum,
    instruction_args_t *args);
void op_zjmp(vm_t *vm, process_t *proc, int opcode);
void op_ldi(vm_t *vm, process_t *proc, int opcode);
int is_valid_reg_type_and_index(instruction_args_t *args);
int get_real_value(vm_t *vm, process_t *proc, int value, int type);
void op_or(vm_t *vm, process_t *proc, int opcode);
void op_xor(vm_t *vm, process_t *proc, int opcode);
void op_lld(vm_t *vm, process_t *proc, int opcode);
int check_args(instruction_args_t *args);
void update_proc(process_t *proc, int value, int reg,
    instruction_args_t *args);
int get_value(process_t *proc, instruction_args_t *args, int index);
void update_process_state(process_t *proc,
    instruction_args_t *args, int value);
void op_lldi(vm_t *vm, process_t *proc, int opcode);
process_t *create_process(int pc, int player_id);
void op_fork(vm_t *vm, process_t *proc, int opcode);
void op_sti(vm_t *vm, process_t *proc, int opcode);
void op_aff(vm_t *vm, process_t *proc, int opcode);
void op_lfork(vm_t *vm, process_t *proc, int opcode);
int check_arguments(instruction_args_t *args);
void dump_memory(vm_t *vm);
int get_dump_cycle(int ac, char **av);
int my_getnbr(char const *str);
int my_strcmp(char *s1, char *s2);
void free_all(vm_t *vm, champion_t **champions, int count);
int is_number(char const *arg);
champion_t **load_all_champions(char **av, int count, vm_t *vm);
int is_duplicate_id(vm_t *vm);
int check_duplicate_id(vm_t *vm, int i);
int get_first_free_id(champion_t **champions);
int is_id_used(champion_t **champions, int id);
champion_t **allocate_champions(int count);

#endif /* MY_H */
