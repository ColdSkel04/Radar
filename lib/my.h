/*
** EPITECH PROJECT, 2025
** my.h
** File description:
** Include the functions of libmy.a.
*/

#include <sys/types.h>
#include <sys/stat.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include <fcntl.h>
#include <math.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>
#include <locale.h>
#include <langinfo.h>
#include <stdint.h>
#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include <SFML/System.h>

#ifndef MI_H
    #define MI_H

typedef struct window_s{
    sfRenderWindow *window;
    sfSprite *sprite;
    sfSprite *clock_bg;
    sfEvent event;
    sfClock *clock;
    sfText *text;
    float seconds;
    float dt;
    int L;
    int S;
} window_t;

typedef struct tower_s{
    sfSprite *sprite;
    sfSprite *sprite_circle;
    int x;
    int y;
    float r;
    struct tower_s *next;
} tower_t;

typedef struct plane_s{
    sfSprite *sprite;
    sfSprite *sprite_square;
    int start_x;
    int start_y;
    int end_x;
    int end_y;
    int speed;
    int delay;
    int destroyed;
    float vector_x;
    float vector_y;
    float root;
    struct plane_s *next;
} plane_t;

typedef struct head_s{
    plane_t *plane;
    tower_t *tower;
} head_t;

int my_putchar(char c);
int my_putnbr(int nb);
int my_putunsnbr(unsigned int nb);
int my_putoct(int nb);
int my_revputoct(int nb);
int my_putstr(const char *str);
int my_putfloat(float nb);
int my_putprinted(int *arg, int count);
int my_putscien(double nb);
int my_puthexa(unsigned int nb);
int my_bigx(unsigned int nb);
int my_putfloat_hexaupper(double nb);
int my_putfloat_hexa(double nb);
int flage_zero(double nb);
int flage_print(double nb);
int flage_decimalprint(int fulldecimal);
int bige_decimalprint(int fulldecimal);
int bige_print(double nb);
int bige_zero(double nb);
int my_bige(double nb);
int flaga(double nb);
int flaga_print(double nb);
int flaga_loop(double nb);
int flaga_big(double nb);
int flaga_print_big(double nb);
int flaga_loop_big(double nb);
int w_di(va_list);
int w_u(va_list);
int w_c(va_list);
int w_s(va_list);
int w_o(va_list);
int w_x(va_list);
int w_x2(va_list);
int w_f(va_list);
int w_e(va_list);
int w_e2(va_list);
int w_a(va_list);
int w_a2(va_list);
int w_p(va_list);
int w_z(va_list);
int w_n(va_list list, int count);
int specifier(const char *format, int count, int i, va_list list);
int my_printf(const char *, ...);
int multi_strcmp2(char *string, char *next);
int multi_strcmp(char *string, ...);
int my_strcmp(char *s1, char *s2);
int my_strlen(char *string);
int my_conststrlen(const char *string);
char *merge_path(const char *str1, char *str2);
int str_to_int(char *str);
int my_filelen(const char *filename);
float my_sqrt(float nb);
char *int_to_str(int nb);
void build(window_t *window, head_t *heads, char *entities);
void events(window_t *window);
int help_radar(int ac, char **av);
int errors(int ac, char **av, char *entities);
void setup_window(window_t *window);
void display(window_t *window, head_t *heads);
void setup_tower(tower_t *tower);
void create_tower(window_t *window, head_t *heads, char *entities, int i);
void display_towers(window_t *window, head_t *heads);
void setup_plane(plane_t *plane);
void create_plane(window_t *window, head_t *heads, char *entities, int i);
int move_plane(window_t *window, plane_t *plane);
void display_planes(window_t *window, head_t *heads);
char *get_entities(const char *file);
int flag_info(char param);
int get_info(char *entities, int i, char param);
void collision(plane_t *current, head_t *heads);
int is_done(head_t *heads);

#endif
