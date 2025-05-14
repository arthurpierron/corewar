/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** recup_args.c
*/

#include "my.h"
#include "op.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

fetch_ctx_t *init_fetch_ctx(vm_t *vm, process_t *proc,
    int opcode, instruction_args_t *args)
{
    fetch_ctx_t *ctx = malloc(sizeof(fetch_ctx_t));

    if (!ctx)
        return NULL;
    ctx->vm = vm;
    ctx->args = args;
    ctx->pc = (proc->pc + 1) % MEM_SIZE;
    ctx->opcode = opcode;
    return ctx;
}

static fetch_ctx_t *create_fetch_ctx(vm_t *vm, process_t *proc,
    int opcode, instruction_args_t *args)
{
    fetch_ctx_t *ctx = init_fetch_ctx(vm, proc, opcode, args);

    if (!ctx) {
        free(args);
        return NULL;
    }
    return ctx;
}

static void process_argument(fetch_ctx_t *ctx, instruction_args_t *args,
    unsigned char coding_byte, int opcode)
{
    int type = 0;
    int size = 0;

    for (int i = 0; i < op_tab[opcode - 1].nbr_args; i++) {
        type = (coding_byte >> (6 - 2 * i)) & 0x03;
        size = get_arg_size(type, opcode);
        set_arg_type_and_value(ctx, i, type);
        ctx->pc = (ctx->pc + size) % MEM_SIZE;
        args->size += size;
    }
}

static int has_coding_byte(int opcode)
{
    return !(opcode == 1 || opcode == 9 || opcode == 12 || opcode == 15);
}

int get_dir_size(fetch_ctx_t *ctx)
{
    int dir_size = 0;

    if (ctx->opcode == 1)
        dir_size = DIR_SIZE;
    else if (ctx->opcode == 9 || ctx->opcode == 12 || ctx->opcode == 15)
        dir_size = IND_SIZE;
    else
        dir_size = DIR_SIZE;
    return dir_size;
}

static void handle_no_coding_byte(fetch_ctx_t *ctx, instruction_args_t *args)
{
    int dir_size = get_dir_size(ctx);

    args->types[0] = T_DIR;
    args->values[0] = read_bytes(ctx->vm, ctx->pc, dir_size);
    ctx->pc = (ctx->pc + dir_size) % MEM_SIZE;
    args->size += dir_size;
}

// name : fetch_args
// args : vm_t *vm, process_t *proc, int opcode
// use : fetch the arguments of the current instruction
instruction_args_t *fetch_args(vm_t *vm, process_t *proc, int opcode)
{
    fetch_ctx_t *ctx = NULL;
    instruction_args_t *args = malloc(sizeof(instruction_args_t));
    unsigned char coding_byte = 0;

    if (!args)
        return NULL;
    init_instruction_args(args);
    ctx = create_fetch_ctx(vm, proc, opcode, args);
    if (!ctx)
        return NULL;
    if (has_coding_byte(opcode)) {
        coding_byte = vm->memory[ctx->pc];
        ctx->pc = (ctx->pc + 1) % MEM_SIZE;
        process_argument(ctx, args, coding_byte, opcode);
        args->size += 1;
    } else {
        handle_no_coding_byte(ctx, args);
    }
    free(ctx);
    return args;
}
