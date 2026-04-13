/*
** EPITECH PROJECT, 2025
** tower.c
** File description:
** Files about towers.
*/

#include "my.h"

void setup_tower(tower_t *tower)
{
    sfTexture *text_tower = sfTexture_createFromFile("assets/tower.png", NULL);
    sfTexture *text_circl = sfTexture_createFromFile("assets/circle.png", NULL);
    sfFloatRect bound_tower;
    sfFloatRect bound_circle;

    tower->sprite = sfSprite_create();
    sfSprite_setTexture(tower->sprite, text_tower, sfTrue);
    sfSprite_setScale(tower->sprite, (sfVector2f){0.35f, 0.35f});
    bound_tower = sfSprite_getLocalBounds(tower->sprite);
    sfSprite_setOrigin(tower->sprite, (sfVector2f){bound_tower.width / 2.f,
            bound_tower.height / 2.f});
    tower->sprite_circle = sfSprite_create();
    sfSprite_setTexture(tower->sprite_circle, text_circl, sfTrue);
    sfSprite_setScale(tower->sprite_circle, (sfVector2f){tower->r, tower->r});
    bound_circle = sfSprite_getLocalBounds(tower->sprite_circle);
    sfSprite_setOrigin(tower->sprite_circle, (sfVector2f)
        {bound_circle.width / 2.f, bound_circle.height / 2.f});
    sfSprite_setColor(tower->sprite_circle, (sfColor){255, 255, 255, 128});
}

void create_tower(window_t *window, head_t *heads, char *entities, int i)
{
    tower_t *tower = malloc(sizeof(tower_t));

    tower->x = get_info(entities, i, 'x') * 0.77;
    tower->y = get_info(entities, i, 'y') * 0.77;
    tower->r = get_info(entities, i, 'a') * 0.05;
    setup_tower(tower);
    sfSprite_setPosition(tower->sprite, (sfVector2f){tower->x, tower->y - 20});
    sfSprite_setPosition(tower->sprite_circle, (sfVector2f)
        {tower->x, tower->y});
    tower->next = heads->tower;
    heads->tower = tower;
}

void display_towers(window_t *window, head_t *heads)
{
    for (tower_t *tower = heads->tower; tower != NULL; tower = tower->next){
        if (window->L == 1)
            sfRenderWindow_drawSprite(window->window,
                tower->sprite_circle, NULL);
        if (window->S == 1)
            sfRenderWindow_drawSprite(window->window, tower->sprite, NULL);
    }
}
