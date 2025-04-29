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

typedef struct s_vm {
    unsigned char memory[MEM_SIZE];
} vm_t;

typedef struct s_champion {
    header_t header;
    unsigned char *code;
} champion_t;

champion_t *load_champion(const char *filepath);
void free_champion(champion_t *champ);
vm_t *init_vm(void);
void free_vm(vm_t *vm);

#endif /* MY_H */
