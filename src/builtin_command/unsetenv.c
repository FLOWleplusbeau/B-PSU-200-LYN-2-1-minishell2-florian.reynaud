/*
** EPITECH PROJECT, 2024
** B-PSU-200-LYN-2-1-minishell1-florian.reynaud
** File description:
** unsetenv
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "../../include/my.h"
#include "../../include/minishell.h"

int my_char_is_in_str(char c, char *str)
{
    for (int i = 0; str[i] != '\0'; i++) {
        if (c == str[i])
            return 1;
    }
    return 0;
}

void my_unsetenv(char ***env, char *env_name)
{
    for (int i = 0; (*env)[i] != NULL; i++) {
        if (my_strncmp(env_name, (*env)[i], my_strlen(env_name)) == 0)
            (*env)[i] = "";
    }
}

int builtin_unsetenv(char **tokens, int num_tokens, char ***env)
{
    if (num_tokens <= 1) {
        my_putstr_error("unsetenv: Too few arguments.\n");
        return 1;
    }
    for (int i = 1; i < num_tokens; i++) {
        if (my_char_is_in_str('*', tokens[i])) {
            my_putstr_error("unsetenv: Can't accept \'*\' charachter.\n");
            return 1;
        }
        my_unsetenv(env, tokens[i]);
    }
    return 0;
}
