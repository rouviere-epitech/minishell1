/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
*/
#include "my.h"

static int print_signal(int sig)
{
    if (my_putstr(strsignal(sig)) < 0)
        return 84;
    if (my_putchar('\n') < 0)
        return 84;
    return 128 + sig;
}

static int check_status(int status)
{
    int sig = 0;
    int exit_code = 0;

    if (WIFEXITED(status)) {
        exit_code = WEXITSTATUS(status);
        return exit_code;
    } else if (WIFSIGNALED(status)) {
        sig = WTERMSIG(status);
        return print_signal(sig);
    }
    return 0;
}

static char *get_command(char *buffer, char *command)
{
    size_t len = my_strlen(command);
    int need_bin_path = 1;

    if (command[0] == '/') {
        need_bin_path = 0;
    } else if (my_strlen(command) > 1 && command[0] == '.'
        && command[1] == '/') {
        need_bin_path = 0;
    }
    if (need_bin_path)
        len += my_strlen(BIN_PATH);
    buffer = malloc(sizeof(char) * (len + 1));
    if (!buffer)
        return NULL;
    buffer[0] = '\0';
    if (need_bin_path)
        my_strcpy(buffer, BIN_PATH);
    my_strcat(buffer, command);
    return buffer;
}

int manage_process(char **array, char **env, pid_t pid)
{
    int status = 0;
    char *buffer = NULL;

    buffer = get_command(buffer, array[0]);
    if (!buffer)
        return 84;
    if (pid == 0) {
        execve(buffer, array, env);
        free(buffer);
        exit(84);
    }
    if (waitpid(pid, &status, 0) == -1) {
        free(buffer);
        return 84;
    }
    free(buffer);
    return check_status(status);
}

int fork_process(char **array, char **env)
{
    pid_t pid;

    pid = fork();
    if (pid == -1)
        return 84;
    return manage_process(array, env, pid);
}
