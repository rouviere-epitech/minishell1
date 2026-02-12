/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
*/
#include "my.h"

int my_exec(char *buffer, char **env, int code)
{
    char **array = NULL;
    int value = 0;

    if (!env)
        return 84;
    array = str_to_word_array(buffer, ' ');
    if (!array)
        return 84;
    if (strcmp(array[0], "cd") == 0)
        return cd_command(array, env, value);
    array = get_command_code(array, code);
    value = fork_process(array, env);
    for (int i = 0; array[i]; i++)
        free(array[i]);
    free(array);
    return value;
}
