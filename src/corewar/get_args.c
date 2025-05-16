/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** get_args.c
*/

#include "my.h"
#include <stdint.h>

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
    if (size == 2)
        return (int16_t)value;
    return value;
}

static int has_short_direct(int opcode)
{
    return (opcode == 9 || opcode == 10 || opcode == 11 ||
        opcode == 12 || opcode == 14 || opcode == 15);
}

int get_arg_size(int type, int opcode)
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

void set_arg_type_and_value(fetch_ctx_t *ctx, int i, int type)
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
