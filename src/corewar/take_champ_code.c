/*
** EPITECH PROJECT, 2024
** B-CPE-200-LIL-2-1-corewar-arthur.pierron
** File description:
** take_champ_code.c
*/

#include "my.h"

static int reverse_int(int value)
{
    return ((value & 0xFF000000) >> 24) |
            ((value & 0x00FF0000) >> 8) |
            ((value & 0x0000FF00) << 8) |
            ((value & 0x000000FF) << 24);
}

static champion_t *create_champion(int fd)
{
    champion_t *champ = malloc(sizeof(champion_t));

    if (!champ)
        return NULL;
    if (read(fd, &champ->header, sizeof(header_t)) != sizeof(header_t)) {
        free(champ);
        return NULL;
    }
    champ->header.prog_size = reverse_int(champ->header.prog_size);
    if (champ->header.magic != COREWAR_EXEC_MAGIC) {
        write(2, "Invalid magic number\n", 22);
        free(champ);
        return NULL;
    }
    champ->load_address = -1;
    return champ;
}

static int read_champion_code(champion_t *champ, int fd)
{
    if (champ->header.prog_size <= 0 || champ->header.prog_size > MEM_SIZE)
        return -1;
    champ->code = malloc(champ->header.prog_size);
    if (!champ->code)
        return -1;
    if (read(fd, champ->code, champ->header.prog_size) !=
    champ->header.prog_size) {
        write(2, "read code failed", 16);
        free(champ->code);
        return -1;
    }
    return 0;
}

// name : load_champion
// args : const char *filepath
// use : load a champion from a file
champion_t *load_champion(const char *filepath)
{
    int fd = open(filepath, O_RDONLY);
    champion_t *champ = NULL;

    if (fd == -1)
        return NULL;
    champ = create_champion(fd);
    if (!champ) {
        close(fd);
        return NULL;
    }
    if (read_champion_code(champ, fd) == -1) {
        close(fd);
        free(champ);
        return NULL;
    }
    close(fd);
    return champ;
}

void free_champion(champion_t *champ)
{
    if (champ) {
        free(champ->code);
        free(champ);
    }
}
