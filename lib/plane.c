/*
** EPITECH PROJECT, 2025
** plane.c
** File description:
** Files about planes
*/

#include "my.h"

void setup_plane(plane_t *plane)
{
    sfTexture *text_plane = sfTexture_createFromFile("assets/plane.png", NULL);
    sfTexture *text_squar = sfTexture_createFromFile("assets/square.png", NULL);
    sfFloatRect bound_plane;
    sfFloatRect bound_square;

    plane->sprite = sfSprite_create();
    plane->destroyed = 0;
    sfSprite_setTexture(plane->sprite, text_plane, sfTrue);
    sfSprite_setScale(plane->sprite, (sfVector2f){0.2f, 0.2f});
    bound_plane = sfSprite_getLocalBounds(plane->sprite);
    sfSprite_setOrigin(plane->sprite, (sfVector2f){bound_plane.width / 2.f,
            bound_plane.height / 2.f});
    plane->sprite_square = sfSprite_create();
    sfSprite_setTexture(plane->sprite_square, text_squar, sfTrue);
    sfSprite_setScale(plane->sprite_square, (sfVector2f){0.30, 0.30});
    bound_square = sfSprite_getLocalBounds(plane->sprite_square);
    sfSprite_setOrigin(plane->sprite_square, (sfVector2f)
        {bound_square.width / 2.f, bound_square.height / 2.f});
}

void create_plane(window_t *window, head_t *heads, char *entities, int i)
{
    plane_t *plane = malloc(sizeof(plane_t));

    setup_plane(plane);
    plane->start_x = get_info(entities, i, 'x') * 0.77;
    plane->start_y = get_info(entities, i, 'y') * 0.77;
    plane->end_x = get_info(entities, i, 'a') * 0.77;
    plane->end_y = get_info(entities, i, 'b') * 0.77;
    plane->speed = get_info(entities, i, 's');
    plane->delay = get_info(entities, i, 'd');
    sfSprite_setPosition(plane->sprite, (sfVector2f)
        {plane->start_x, plane->start_y});
    sfSprite_setPosition(plane->sprite_square, (sfVector2f)
        {plane->start_x, plane->start_y});
    if (plane->start_x < plane->end_x)
        sfSprite_setScale(plane->sprite, (sfVector2f){-0.2f, 0.2f});
    plane->next = heads->plane;
    heads->plane = plane;
}

int check_pos(window_t *window, plane_t *plane)
{
    sfVector2f pos = sfSprite_getPosition(plane->sprite);
    float dist_x = plane->end_x - pos.x;
    float dist_y = plane->end_y - pos.y;
    float distance = my_sqrt(dist_x * dist_x + dist_y * dist_y);

    if (distance < plane->speed * window->dt){
        sfSprite_setPosition(plane->sprite, (sfVector2f)
            {plane->end_x, plane->end_y});
        plane->destroyed = 1;
        return 1;
    }
    return 0;
}

int move_plane(window_t *window, plane_t *plane)
{
    if (window->seconds < plane->delay || check_pos(window, plane) == 1 ||
        plane->destroyed == 1)
        return 0;
    plane->vector_x = plane->end_x - plane->start_x;
    plane->vector_y = plane->end_y - plane->start_y;
    plane->root = my_sqrt(plane->vector_x * plane->vector_x +
        plane->vector_y * plane->vector_y);
    if (plane->root > 0){
        plane->vector_x /= plane->root;
        plane->vector_y /= plane->root;
    }
    sfSprite_move(plane->sprite, (sfVector2f){plane->vector_x * plane->speed *
            window->dt, plane->vector_y * plane->speed * window->dt});
    sfSprite_move(plane->sprite_square, (sfVector2f){
            plane->vector_x * plane->speed * window->dt, plane->vector_y *
            plane->speed * window->dt});
    return 1;
}

void display_planes(window_t *window, head_t *heads)
{
    for (plane_t *plane = heads->plane; plane != NULL; plane = plane->next){
        collision(plane, heads);
        if (move_plane(window, plane) == 0)
            continue;
        if (window->L == 1)
            sfRenderWindow_drawSprite(window->window,
                plane->sprite_square, NULL);
        if (window->S == 1)
            sfRenderWindow_drawSprite(window->window, plane->sprite, NULL);
    }
}
