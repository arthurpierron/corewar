/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** dump.c
*/

#include "my.h"

int is_number(char const *arg)
{
    int i = 0;

    while (arg[i] != '\0') {
        if (arg[i] == '-' && i == 0)
            i++;
        if (arg[i] >= '0' && arg[i] <= '9')
            i++;
        else
            return 1;
    }
    return 0;
}

int find_dump_flag(int ac, char **av)
{
    for (int i = 1; i < ac - 1; i++)
        if (my_strcmp(av[i], "-dump") == 0 && av[i + 1])
            return i;
    return -1;
}

int get_dump_cycle(int ac, char **av)
{
    int dump_index = find_dump_flag(ac, av);

    if (dump_index != -1) {
        if (is_number(av[dump_index + 1]))
            return -2;
        return my_getnbr(av[dump_index + 1]);
    }
    return -1;
}

void my_puthex_byte(unsigned char byte)
{
    char *base = "0123456789ABCDEF";

    my_putchar(base[byte / 16]);
    my_putchar(base[byte % 16]);
}

void dump_memory(vm_t *vm)
{
    int i = 0;
    int j = 0;

    while (i < MEM_SIZE) {
        j = 0;
        while (j < 32 && i < MEM_SIZE) {
            my_puthex_byte(vm->memory[i]);
            i++;
            j++;
        }
        my_putchar('\n');
    }
}
