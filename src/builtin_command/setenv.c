/*
** EPITECH PROJECT, 2024
** B-PSU-200-LYN-2-1-minishell1-florian.reynaud
** File description:
** setenv
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "../../include/my.h"
#include "../../include/minishell.h"

static int my_is_letter(char c)
{
    if (c >= 'a' && c <= 'z') {
        return 1;
    }
    if (c >= 'A' && c <= 'Z') {
        return 1;
    }
    return 0;
}

void my_setenv(char ***env, char *env_name, char *env_value)
{
    char *name = my_strdup(env_name);
    char *value = my_strdup(env_value == NULL ? "" : env_value);
    char *new_env_line = my_strcat(name, "=");
    char **new_env = NULL;

    if (get_env_value(*env, env_name) != NULL)
        my_unsetenv(env, env_name);
    new_env_line = my_strcat(new_env_line, value);
    for (int i = 0; (*env)[i] != NULL; i++) {
        if (my_strncmp((*env)[i], name, my_strlen(name)) == 0) {
            (*env)[i] = new_env_line;
            return;
        }
    }
    new_env = malloc(sizeof(char *) * (get_nb_env_args(*env) + 2));
    for (int i = 0; (*env)[i] != NULL; i++)
        new_env[i] = (*env)[i];
    new_env[get_nb_env_args(*env)] = new_env_line;
    new_env[get_nb_env_args(*env) + 1] = NULL;
    *env = new_env;
}

int builtin_setenv(char **tokens, int num_tokens, char ***env)
{
    if (num_tokens == 1) {
        builtin_env(*env);
        return 0;
    }
    if (num_tokens <= 2) {
        my_putstr_error("setenv: Too few arguments.\n");
        return 1;
    }
    if (!my_is_letter(tokens[1][0])) {
        my_putstr_error("setenv: Variable name must begin with a letter.\n");
        return 1;
    }
    if (num_tokens > 3) {
        my_putstr_error("setenv: Too many arguments.\n");
        return 1;
    }
    my_setenv(env, tokens[1], tokens[2]);
    return 0;
}
