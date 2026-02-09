/*
** EPITECH PROJECT, 2025
** my_isneg
** File description:
** Returns P if number is positive or null, N if negative
*/
#include "my.h"

int my_isneg(int n)
{
    if (n >= 0) {
        if (my_putchar(80) != 0)
            return 84;
    } else {
        if (my_putchar(78) != 0)
            return 84;
    }
    if (my_putchar('\n') != 0)
        return 84;
    return 0;
}
