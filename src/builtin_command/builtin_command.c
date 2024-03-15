/*
** EPITECH PROJECT, 2024
** B-PSU-200-LYN-2-1-minishell1-florian.reynaud
** File description:
** builtin_function
*/
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "../../include/my.h"
#include "../../include/minishell.h"




int execute_builtin_command(char **tokens, char ***env)
{
    int num_tokens = get_num_tokens(tokens);

    if (my_strcmp(tokens[0], "exit") == 0){
        return builtin_exit(tokens, num_tokens);
    }
    if (my_strcmp(tokens[0], "cd") == 0) {
        return builtin_cd(tokens, num_tokens, env);
    }
    if (my_strcmp(tokens[0], "env") == 0)
        return builtin_env(*env);
    if (my_strcmp(tokens[0], "setenv") == 0)
        return builtin_setenv(tokens, num_tokens, env);
    if (my_strcmp(tokens[0], "unsetenv") == 0)
        return builtin_unsetenv(tokens, num_tokens, env);
    return -1;
}
