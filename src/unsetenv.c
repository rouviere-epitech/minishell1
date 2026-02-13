/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
*/
#include "my.h"

static char **unset_function(char **env, char *key, int pos)
{
    int index = find_env_index(env, key);
    int count = count_env(env);
    char **new_env = malloc(sizeof(char *) * count);

    if (!new_env)
        return env;
    if (index == -1) {
        free(new_env);
        return env;
    }
    for (int i = 0; i < count; i++) {
        if (index != i) {
            new_env[pos] = env[i];
            pos++;
        } else
            free(env[i]);
    }
    new_env[pos] = NULL;
    free(env);
    return new_env;
}

int my_unsetenv(char ***env, char **array)
{
    int pos = 0;

    if (!array[1]) {
        if (my_putstr("unsetenv: Too few arguments.\n") < 0)
            return 84;
        for (int i = 0; array[i]; i++)
            free(array[i]);
        free(array);
        return 1;
    }
    *env = unset_function(*env, array[1], pos);
    for (int i = 0; array[i]; i++)
        free(array[i]);
    free(array);
    return 0;
}
