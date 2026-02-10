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

static int print_header(char **array, char **env)
{
    pid_t pid;

    pid = fork();
    if (pid == -1)
        return 84;
    return manage_process(array, env, pid);
}

static int call_command(char *buffer, char **env, int code)
{
    char **array = NULL;
    int value = 0;

    if (!env)
        return 84;
    array = str_to_word_array(buffer, ' ');
    if (!array)
        return 84;
    for (int i = 0; array[i]; i++) {
        if (my_strcmp(array[i], "$?") == 0) {
            free(array[i]);
            array[i] = my_int_to_str(code);
        }
    }
    value = print_header(array, env);
    for (int i = 0; array[i]; i++)
        free(array[i]);
    free(array);
    return value;
}

int loop_terminal(char **env, int value, int input, size_t bufsize)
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
        value = call_command(buffer, env, value);
    }
    free(buffer);
    return 0;
}

int main(int argc, char **argv, char **env)
{
    int value = 0;
    int input = 0;
    size_t bufsize = 0;

    if (argc != 1 || !argv)
        return 84;
    value = loop_terminal(env, value, input, bufsize);
    return value;
}
