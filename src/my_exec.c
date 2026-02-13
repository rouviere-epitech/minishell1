/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
*/
#include "my.h"

static int command_not_found(int value, char *buffer)
{
    if (value == 84) {
        if (my_putstr(buffer) < 0)
            return 84;
        if (my_putstr(": Command not found.\n") < 0)
            return 84;
        value = 1;
    }
    return value;
}

static int modify_env(char ***env, char **array)
{
    if (!array[1]) {
        if (my_putstr("setenv: Too few arguments.\n") < 0)
            return 84;
        for (int i = 0; array[i]; i++)
            free(array[i]);
        free(array);
        return 1;
    }
    *env = update_env(*env, array[1], array[2] ? array[2] : "");
    for (int i = 0; array[i]; i++)
        free(array[i]);
    free(array);
    return 0;
}

int my_exec(char *buffer, char ***env, int code)
{
    char **array = NULL;
    int value = 0;

    array = str_to_word_array(buffer, ' ');
    if (!env || !*env || !array)
        return 84;
    if (my_strcmp(array[0], "cd") == 0)
        return cd_command(array, *env, value);
    if (my_strcmp(array[0], "setenv") == 0)
        return modify_env(env, array);
    if (my_strcmp(array[0], "unsetenv") == 0)
        return my_unsetenv(env, array);
    array = get_command_code(array, code);
    value = fork_process(array, *env);
    value = command_not_found(value, array[0]);
    for (int i = 0; array[i]; i++)
        free(array[i]);
    free(array);
    return value;
}
