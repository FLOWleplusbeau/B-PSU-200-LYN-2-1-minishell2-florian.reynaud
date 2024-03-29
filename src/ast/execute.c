/*
** EPITECH PROJECT, 2024
** B-PSU-200-LYN-2-1-minishell2-florian.reynaud
** File description:
** execute
*/
#include "../../include/minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int execute_ast_command(ast_node *node, char ***env)
{
    int rv = 0;

    if (node->left != NULL)
        rv = execute_ast_node(node->left, env);
    rv = do_command(node->value, env);
    if (node->right != NULL)
        rv = execute_ast_node(node->right, env);
    return rv;
}

static int execute_ast_pipe(ast_node *node, char ***env)
{
    int rv = 0;
    int pipefd[2];

    pipe(pipefd);
    if (node->left != NULL)
        rv = do_command_pipe(node->left->value, env, pipefd);
    close(pipefd[1]);
    dup2(pipefd[0], STDIN_FILENO);
    close(pipefd[0]);
    if (node->right != NULL)
        rv = execute_ast_node(node->right, env);
    return rv;
}

int execute_ast_node(ast_node *node, char ***env)
{
    switch (node->type) {
        case COMMAND:
            return execute_ast_command(node, env);
        case PIPE:
            return execute_ast_pipe(node, env);
        default:
            return 0;
    }
}
