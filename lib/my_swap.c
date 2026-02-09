/*
** EPITECH PROJECT, 2025
** my_swap
** File description:
** Swaps two integers
*/
void my_swap(int *a, int *b)
{
    int c = *b;

    *b = *a;
    *a = c;
}
