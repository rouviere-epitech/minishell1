/*
** EPITECH PROJECT, 2025
** main
** File description:
** just a main to test
*/
#include "my.h"

void update_env(char **env, char *key, char *value)
{
    int i = 0;
    char *new_entry = NULL;
    int key_len = my_strlen(key);
    int total_len = 0;

    while (env[i]) {
        if (my_strncmp(env[i], key, key_len) == 0 && env[i][key_len] == '=') {
            total_len = key_len + 1 + my_strlen(value) + 1;
            new_entry = malloc(total_len);
            my_strcpy(new_entry, key);
            my_strcat(new_entry, "=");
            my_strcat(new_entry, value);
            free(env[i]);
            env[i] = new_entry;
            return;
        }
        i++;
    }
}
