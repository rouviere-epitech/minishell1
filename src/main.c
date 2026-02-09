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
    return 0;
}

static int check_status(int status)
{
    int sig = 0;

    if (my_putstr("Status: ") < 0)
        return 84;
    if (WIFEXITED(status)) {
        my_putstr("OK\n");
    } else if (WIFSIGNALED(status)) {
        sig = WTERMSIG(status);
        return print_signal(sig);
    }
    return 0;
}

int manage_process(char **array, char **env, pid_t pid)
{
    int status = 0;

    if (my_put_nbr(pid) != 0)
        return 84;
    if (pid == 0) {
        if (my_putstr("\nChild PID: ") < 0)
            return 84;
        if (my_put_nbr(getpid()) != 0)
            return 84;
        if (my_putchar('\n') < 0)
            return 84;
        execve(array[0], array, env);
        exit(84);
    }
    if (waitpid(pid, &status, 0) == -1)
        return 84;
    if (my_putstr("Program terminated.\n") < 0)
        return 84;
    return check_status(status);
}

static int print_header(char **array, char **env)
{
    int len_array = 0;
    pid_t pid;

    for (int i = 1; array[i]; i++)
        len_array++;
    if (my_putstr("Program name: ") < 0)
        return 84;
    if (my_putstr(array[0]) < 0)
        return 84;
    if (my_putstr("\nNb args: ") < 0)
        return 84;
    if (my_put_nbr(len_array) != 0)
        return 84;
    if (my_putstr("\nPID: ") < 0)
        return 84;
    pid = fork();
    if (pid == -1)
        return 84;
    return manage_process(array, env, pid);
}

static int call_command(int argc, char **argv, char **env)
{
    char **array = NULL;

    if (argc != 2 || !env)
        return 84;
    array = str_to_word_array(argv[1], ' ');
    if (!array)
        return 84;
    return print_header(array, env);
}

int main(int argc, char **argv, char **env)
{
    return call_command(argc, argv, env);
}
