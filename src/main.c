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
