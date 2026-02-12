/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
*/
#include "my.h"

char **get_command_code(char **array, int code)
{
    for (int i = 0; array[i]; i++) {
        if (my_strcmp(array[i], "$?") == 0) {
            free(array[i]);
            array[i] = my_int_to_str(code);
        }
    }
    return array;
}
