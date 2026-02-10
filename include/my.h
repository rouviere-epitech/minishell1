/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#ifndef MY
    #define MY
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>
    #include <signal.h>
    #include <stdint.h>
    #include <sys/types.h>
    #include <sys/wait.h>
    #define INT_LEN 12
    #define BIN_PATH "/bin/"

int my_put_nbr(int nb);
int my_putchar(char c);
int my_putstr(char const *str);
char *my_strcat(char *dest, char const *src);
int my_strcmp(char *s1, char *s2);
char *my_strcpy(char *dest, char const *src);
char *my_strdup(char *str);
int my_strlen(char const *str);
char **str_to_word_array(char *str, char delim);
char *my_revstr(char *str);
char *my_int_to_str(int value);
#endif /* MY */
