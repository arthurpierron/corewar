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

void init_instruction_args(instruction_args_t *args)
{
    int i = 0;

    while (i < MAX_ARGS_NUMBER) {
        args->types[i] = 0;
        args->values[i] = 0;
        i++;
    }
    args->size = 0;
}

int read_bytes(vm_t *vm, int pos, int size)
{
    int value = 0;

    for (int i = 0; i < size; i++) {
        value <<= 8;
        value |= vm->memory[(pos + i) % MEM_SIZE];
    }
    return value;
}

int has_short_direct(int opcode)
{
    return (opcode == 9 || opcode == 10 || opcode == 11 ||
        opcode == 12 || opcode == 14 || opcode == 15);
}

static int get_arg_size(int type, int opcode)
{
    if (type == 0x01)
        return 1;
    if (type == 0x02) {
        if (has_short_direct(opcode))
            return IND_SIZE;
        else
            return DIR_SIZE;
    }
    if (type == 0x03)
        return IND_SIZE;
    return 0;
}

static void set_arg_type_and_value(fetch_ctx_t *ctx, int i, int type)
{
    int size = get_arg_size(type, ctx->opcode);
    int value = read_bytes(ctx->vm, ctx->pc, size);

    switch (type) {
        case 0x01:
            ctx->args->types[i] = T_REG;
            break;
        case 0x02:
            ctx->args->types[i] = T_DIR;
            break;
        case 0x03:
            ctx->args->types[i] = T_IND;
            break;
        default:
            ctx->args->types[i] = 0;
            ctx->args->values[i] = 0;
            return;
    }
    ctx->args->values[i] = value;
}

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

instruction_args_t *fetch_args(vm_t *vm, process_t *proc, int opcode)
{
    unsigned char coding_byte = 0;
    fetch_ctx_t *ctx = NULL;
    instruction_args_t *args = malloc(sizeof(instruction_args_t));

    if (!args)
        return NULL;
    ctx = create_fetch_ctx(vm, proc, opcode, args);
    if (!ctx)
        return NULL;
    coding_byte = vm->memory[ctx->pc];
    init_instruction_args(args);
    process_argument(ctx, args, coding_byte, opcode);
    args->size += 1;
    return args;
}
