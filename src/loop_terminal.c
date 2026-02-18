/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
*/
#include "my.h"

int loop_terminal(char ***env, int value, int input, size_t bufsize)
{
    char *buffer = NULL;

    while (1) {
        if (write(1, "$> ", 3) < 0) {
            free(buffer);
            return 84;
        }
        input = getline(&buffer, &bufsize, stdin);
        if (input == -1)
            break;
        if (input > 0 && buffer[input - 1] == '\n')
            buffer[input - 1] = '\0';
        if (buffer[0] == '\0')
            continue;
        if (my_strcmp(buffer, "exit") == 0)
            break;
        value = my_exec(buffer, env, value);
    }
    free(buffer);
    return value;
}
