/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
*/
#include "my.h"

static int go_root(char *home, char *new_path, char **env)
{
    if (!home) {
        my_putstr("cd: HOME not set\n");
        return 1;
    }
    new_path = getcwd(NULL, 0);
    if (new_path) {
        env = update_env(env, "OLDPWD", new_path);
        free(new_path);
    }
    chdir(home);
    env = update_env(env, "PWD", home);
    return 0;
}

static int go_old_cd(char *old, char *new_path, char **env)
{
    if (!old) {
        my_putstr("cd: OLDPWD not set\n");
        return 1;
    }
    new_path = getcwd(NULL, 0);
    old = my_strdup(old);
    if (new_path) {
        env = update_env(env, "OLDPWD", new_path);
        free(new_path);
    }
    chdir(old);
    env = update_env(env, "PWD", old);
    free(old);
    return 0;
}

static int go_path(char *new_path, char **array)
{
    free(new_path);
    if (my_putstr(array[1]) < 0)
        return 84;
    if (my_putstr(": ") < 0)
        return 84;
    if (my_putstr(strerror(errno)) < 0)
        return 84;
    if (my_putchar('\n') < 0)
        return 84;
    return 1;
}

static int check_actions(char *new_path, char **env, char **array)
{
    new_path = getcwd(NULL, 0);
    if (new_path)
        env = update_env(env, "OLDPWD", new_path);
    if (chdir(array[1]) != 0) {
        return go_path(new_path, array);
    }
    free(new_path);
    new_path = getcwd(NULL, 0);
    if (new_path) {
        env = update_env(env, "PWD", new_path);
        free(new_path);
    }
    return 0;
}

int change_directory(char **array, char **env, char *home, char *old)
{
    int i = 0;
    char *new_path = NULL;
    int value = 0;

    while (array[value])
        value++;
    while (env[i]) {
        if (my_strncmp(env[i], "HOME=", 5) == 0)
            home = env[i] + 5;
        if (my_strncmp(env[i], "OLDPWD=", 7) == 0)
            old = env[i] + 7;
        i++;
    }
    if (value == 1 || (value > 1 && my_strcmp(array[1], "~") == 0)) {
        return go_root(home, new_path, env);
    }
    if (my_strcmp(array[1], "-") == 0) {
        return go_old_cd(old, new_path, env);
    }
    return check_actions(new_path, env, array);
}
