/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
*/
#include "my.h"

int cd_command(char **array, char **env, int value)
{
    char *home = NULL;
    char *old = NULL;

    value = change_directory(array, env, home, old);
    for (int i = 0; array[i]; i++)
        free(array[i]);
    free(array);
    return value;
}
