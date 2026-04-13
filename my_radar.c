/*
** EPITECH PROJECT, 2025
** my_radar.c
** File description:
** Main file of my_radar.
*/

#include "lib/my.h"

int errors(int ac, char **av, char *entities)
{
    int fd;

    if (av[1][0] == '-' && av[1][1] == 'h' && av[1][2] == '\0')
        return 0;
    fd = open((const char *)av[1], O_RDONLY);
    if (fd == -1 || entities[0] == '\0'){
        my_putstr("Script not found.\n");
        close(fd);
        return 84;
    }
    close(fd);
    for (int i = 0; entities[i] != '\0'; i++){
        if (entities[i] != 'A' && entities[i] != 'T' && entities[i] != ' '
            && entities[i] != '\n' && (entities[i] < 48 || entities[i] > 57)){
            my_putstr("Script incorrect.\n");
            return 84;
        }
    }
    return 0;
}

int help_radar(int ac, char **av)
{
    if (av[1][0] == '-' && av[1][1] == 'h' && av[1][2] == '\0'){
        my_putstr("Air traffic simulation panel\nUSAGE\n  ./my_radar ");
        my_putstr("[OPTIONS] path_to_script\n    path_to_script    The path");
        my_putstr(" to the script file.\nOPTIONS\n  -h                print");
        my_putstr(" the usage and quit.\nUSER INTERACTIONS\n  'L' key      ");
        my_putstr("  enable/disable hitboxes and areas.\n  'S' key        ");
        my_putstr("enable/disable sprites.\n");
        return 1;
    }
    return 0;
}

void events(window_t *window)
{
    while (sfRenderWindow_pollEvent(window->window, &window->event)){
        if (window->event.type == sfEvtClosed)
            sfRenderWindow_close(window->window);
        if (window->event.type != sfEvtKeyPressed)
            return;
        if (window->event.key.code == sfKeyL)
            window->L *= -1;
        if (window->event.key.code == sfKeyS)
            window->S *= -1;
    }
}

void build(window_t *window, head_t *heads, char *entities)
{
    for (int i = 0; entities[i] != '\0'; i++){
        if (entities[i] == 'T')
            create_tower(window, heads, entities, i + 2);
        if (entities[i] == 'A')
            create_plane(window, heads, entities, i + 2);
    }
}

int main(int ac, char **av)
{
    window_t *window = malloc(sizeof(window_t));
    tower_t *tower = malloc(sizeof(tower_t));
    plane_t *plane = malloc(sizeof(plane_t));
    head_t *heads = malloc(sizeof(head_t));
    char *entities = get_entities(av[1]);

    heads->plane = NULL;
    heads->tower = NULL;
    if (ac != 2 || errors(ac, av, entities) == 84)
        return 84;
    if (help_radar(ac, av) == 1)
        return 0;
    setup_window(window);
    build(window, heads, entities);
    while (sfRenderWindow_isOpen(window->window) && is_done(heads) == 0){
        events(window);
        display(window, heads);
    }
    return 0;
}
