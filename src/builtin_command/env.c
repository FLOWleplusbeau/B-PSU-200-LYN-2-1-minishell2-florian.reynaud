/*
** EPITECH PROJECT, 2024
** B-PSU-200-LYN-2-1-minishell1-florian.reynaud
** File description:
** env
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include "../../include/my.h"
#include "../../include/minishell.h"

int get_nb_env_args(char **tokens)
{
    int i;

    for (i = 0; tokens[i] != NULL; i++);
    return i;
}

int get_env_position(char **env, char *env_var)
{
    int len_env_var = my_strlen(env_var);

    for (int i = 0; env[i] != NULL; i++) {
        if (my_strncmp(env[i], env_var, len_env_var) == 0)
            return i;
    }
    return -1;
}

char *get_env_value(char **env, char *env_var)
{
    int len_env_var = my_strlen(env_var);

    for (int i = 0; env[i] != NULL; i++) {
        if (my_strncmp(env[i], env_var, len_env_var) == 0){
            strtok(env[i], "=");
            return strtok(NULL, "=");
        }
    }
    return NULL;
}

int builtin_env(char **env)
{
    for (int i = 0; env[i] != NULL; i++){
        my_putstr(env[i]);
        if (env[i][0] != '\0')
            my_putchar('\n');
    }
    return 0;
}
