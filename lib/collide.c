/*
** EPITECH PROJECT, 2025
** collide.c
** File description:
** File to handle collisions.
*/

#include "my.h"

int is_done(head_t *heads)
{
    for (plane_t *plane = heads->plane; plane != NULL; plane = plane->next){
        if (plane->destroyed == 0)
            return 0;
    }
    return 1;
}

char *int_to_str(int nb)
{
    char *str = malloc(sizeof(16));
    char c;
    int i = 0;

    if (nb == 0)
        return ("0");
    while (nb > 0){
        str[i] = (nb % 10) + '0';
        i++;
        nb = nb / 10;
    }
    str[i] = '\0';
    i--;
    for (int j = 0; j < i; j++){
        c = str[j];
        str[j] = str[i];
        str[i] = c;
        i--;
    }
    return (str);
}

float my_sqrt(float nb)
{
    float guess = 0;
    float prev = 0;

    if (nb < 0)
        return -1.0;
    if (nb == 0)
        return 0.0;
    guess = nb / 2.0;
    for (int i = 0; i < 50; i++){
        prev = guess;
        guess = 0.5 * (guess + nb / guess);
        if (prev == guess)
            break;
    }
    return guess;
}

int check_if_in_tower_area(plane_t *current, head_t *heads)
{
    sfFloatRect square_pos = sfSprite_getGlobalBounds(current->sprite_square);
    sfFloatRect circle_pos;
    sfFloatRect intersection;

    for (tower_t *tower = heads->tower; tower != NULL; tower = tower->next) {
        circle_pos = sfSprite_getGlobalBounds(tower->sprite_circle);
        if (sfFloatRect_intersects(&square_pos, &circle_pos, &intersection))
            return 1;
    }
    return 0;
}

void collision(plane_t *current, head_t *heads)
{
    sfFloatRect current_pos = sfSprite_getGlobalBounds(current->sprite_square);
    sfFloatRect plane_pos;
    sfFloatRect intersection;

    if (check_if_in_tower_area(current, heads) == 1)
        return;
    for (plane_t *plane = heads->plane; plane != NULL; plane = plane->next){
        if (plane == current || plane->destroyed == 1)
            continue;
        plane_pos = sfSprite_getGlobalBounds(plane->sprite_square);
        if (sfFloatRect_intersects(&current_pos, &plane_pos, &intersection)){
            current->destroyed = 1;
            plane->destroyed = 1;
        }
    }
}
