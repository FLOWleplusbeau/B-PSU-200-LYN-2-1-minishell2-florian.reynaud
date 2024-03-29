/*
** EPITECH PROJECT, 2024
** bsMinishell
** File description:
** main
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "../include/my.h"
#include "../include/minishell.h"

int choose_execute(char **tokens, char ***env)
{
    int return_value = execute_builtin_command(tokens, env);

    if (return_value == -1) {
        return_value = execute_command(tokens, *env);
    }
    return return_value;
}

static char *get_input(void)
{
    char *input = NULL;
    long unsigned int size_input = 0;

    size_input = getline(&input, &size_input, stdin);
    if (size_input == -1)
        return NULL;
    input[size_input - 1] = '\0';
    return input;
}

static void put_prompt(void)
{
    if (isatty(0))
        my_putstr("$> ");
}

static int do_command(char *command, char ***env)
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

static int execute_ast_node(ast_node *node, char ***env)
{
    int rv = 0;

    if (node->left != NULL)
        rv = execute_ast_node(node->left, env);
    if (node->type == COMMAND)
        rv = do_command(node->value, env);
    if (node->right != NULL)
        rv = execute_ast_node(node->right, env);
    return rv;
}

int main(int ac, char **av, char **env)
{
    char *input;
    ast_node *root;
    int return_value = 0;

    while (1) {
        put_prompt();
        input = get_input();
        if (!input)
            break;
        root = build_ast(input);
        return_value = execute_ast_node(root, &env);
        free_ast_node(root);
    }
    return return_value;
}
