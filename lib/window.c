/*
** EPITECH PROJECT, 2025
** start.c
** File description:
** Functions before loop
*/

#include "my.h"

void setup_clock(window_t *window)
{
    sfTexture *texture = sfTexture_createFromFile("assets/clock_bg.png", NULL);
    sfFont *font = sfFont_createFromFile("assets/font.otf");

    window->text = sfText_create();
    sfText_setFont(window->text, font);
    sfText_setCharacterSize(window->text, 50);
    sfText_setPosition(window->text, (sfVector2f){131.f, 30.f});
    window->seconds = 0;
    window->clock_bg = sfSprite_create();
    sfSprite_setTexture(window->clock_bg, texture, sfTrue);
    sfSprite_setScale(window->clock_bg, (sfVector2f){0.5f, 0.2f});
    sfSprite_setPosition(window->clock_bg, (sfVector2f){25.f, 15.f});
}

void setup_window(window_t *window)
{
    sfTexture *texture = sfTexture_createFromFile("assets/map.png", NULL);
    sfVector2u size;
    sfVector2u size_map;
    float x = 0;
    float y = 0;

    window->sprite = sfSprite_create();
    window->window = sfRenderWindow_create((sfVideoMode){1920, 1080, 32},
        "My_radar", sfResize | sfClose, NULL);
    size = sfRenderWindow_getSize(window->window);
    size_map = sfTexture_getSize(texture);
    x = size.x / (float)size_map.x;
    y = size.y / (float)size_map.y;
    window->clock = sfClock_create();
    window->L = 1;
    window->S = 1;
    sfSprite_setTexture(window->sprite, texture, sfTrue);
    sfSprite_setScale(window->sprite, (sfVector2f){x, y});
    setup_clock(window);
}

void display(window_t *window, head_t *heads)
{
    window->dt = sfTime_asSeconds(sfClock_restart(window->clock));
    window->seconds += window->dt;
    sfText_setString(window->text, int_to_str((int)window->seconds));
    sfRenderWindow_drawSprite(window->window, window->sprite, NULL);
    display_towers(window, heads);
    display_planes(window, heads);
    sfRenderWindow_drawSprite(window->window, window->clock_bg, NULL);
    sfRenderWindow_drawText(window->window, window->text, NULL);
    sfRenderWindow_display(window->window);
}
