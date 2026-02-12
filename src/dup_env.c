/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
*/
#include "my.h"

char **dup_env(char **env)
{
    int i = 0;
    char **new_env = NULL;

    while (env[i])
        i++;
    new_env = malloc(sizeof(char *) * (i + 1));
    if (!new_env)
        return NULL;
    for (int j = 0; j < i; j++) {
        new_env[j] = my_strdup(env[j]);
        if (!new_env[j])
            return NULL;
    }
    new_env[i] = NULL;
    return new_env;
}
