/*
** EPITECH PROJECT, 2024
** B-PSU-200-LYN-2-1-minishell2-florian.reynaud
** File description:
** my_strndup
*/
#include <stdlib.h>

static int my_strlen789(char const *str)
{
    int i = 0;

    while (str[i] != '\0') {
        i++;
    }
    return (i);
}

char *my_strndup(char const *src, int n)
{
    char *dest;
    int len = my_strlen789(src);
    int i = 0;

    if (n < len)
        len = n;
    dest = malloc(len + 1);
    for (i = 0; i < len; i++){
        dest[i] = src[i];
    }
    dest[i] = '\0';
    return dest;
}
