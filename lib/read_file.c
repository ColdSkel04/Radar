/*
** EPITECH PROJECT, 2025
** read_file.c
** File description:
** Said in the name
*/

#include "my.h"

char *get_entities(const char *file)
{
    int fd = open(file, O_RDONLY);
    int size = my_filelen(file);
    char *str = malloc(size + 1);
    ssize_t bytes = read(fd, str, size);

    str[size] = '\0';
    close(fd);
    return str;
}

int flag_info(char param)
{
    if (param == 'y')
        return 1;
    if (param == 'a')
        return 2;
    if (param == 'b')
        return 3;
    if (param == 's')
        return 4;
    if (param == 'd')
        return 5;
    return 0;
}

int get_info(char *entities, int i, char param)
{
    int coord = 0;
    int type = flag_info(param);

    while (type != 0){
        if (entities[i] == ' ')
            type--;
        i++;
    }
    while (entities[i] >= 48 && entities[i] <= 57){
        coord = coord * 10 + (entities[i] - '0');
        i++;
    }
    return coord;
}
