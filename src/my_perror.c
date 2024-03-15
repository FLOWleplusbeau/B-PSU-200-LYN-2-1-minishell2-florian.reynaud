/*
** EPITECH PROJECT, 2024
** B-PSU-200-LYN-2-1-minishell1-florian.reynaud
** File description:
** my_perror
*/

#include <string.h>
#include <errno.h>
#include "../include/my.h"

void my_perror(char *str)
{
    char *error_message = strerror(errno);

    my_putstr_error(str);
    my_putstr_error(": ");
    my_putstr_error(error_message);
    my_putstr_error(".");
}

void my_perror_command(char *str)
{
    char *error_message = strerror(errno);

    my_putstr_error(str);
    my_putstr_error(": ");
    if (errno == 2) {
        my_putstr_error("Command not found");
    } else {
        my_putstr_error(error_message);
    }
    my_putstr_error(".\n");
    my_putchar('\n');
}
