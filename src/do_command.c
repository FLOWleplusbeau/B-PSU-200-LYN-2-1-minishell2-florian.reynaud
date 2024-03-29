/*
** EPITECH PROJECT, 2024
** B-PSU-200-LYN-2-1-minishell2-florian.reynaud
** File description:
** do_command
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "../include/minishell.h"

static int choose_execute(char **tokens, char ***env)
{
    int return_value = execute_builtin_command(tokens, env);

    if (return_value == -1) {
        return_value = execute_command(tokens, *env);
    }
    return return_value;
}

static int choose_execute_pipe(char **tokens, char ***env, int *pipefd)
{
    int return_value = execute_builtin_command(tokens, env);

    if (return_value == -1) {
        return_value = execute_command_pipe(tokens, *env, pipefd);
    }
    return return_value;
}

int do_command(char *command, char ***env)
{
    char **tokens;
    int return_value = 0;

    if (command == NULL)
        return return_value;
    tokens = get_tokens(command);
    if (tokens[0] != NULL) {
        return_value = choose_execute(tokens, env);
        free(tokens);
    }
    return return_value;
}

int do_command_pipe(char *command, char ***env, int *pipefd)
{
    char **tokens;
    int return_value = 0;

    if (command == NULL)
        return return_value;
    tokens = get_tokens(command);
    if (tokens[0] != NULL) {
        return_value = choose_execute_pipe(tokens, env, pipefd);
        free(tokens);
    }
    return return_value;
}
