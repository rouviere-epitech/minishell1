/*
** EPITECH PROJECT, 2025
** my_show_word_array
** File description:
** Prints an array of words
*/
#include "my.h"

int my_show_word_array(char *const *tab)
{
    for (int i = 0; tab[i] != 0; i++) {
        if (my_putstr(tab[i]) != 0)
            return 84;
        if (my_putchar('\n') != 0)
            return 84;
    }
    return 0;
}
