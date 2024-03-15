/*
** EPITECH PROJECT, 2024
** B-PSU-200-LYN-2-1-minishell1-florian.reynaud
** File description:
** tokens
*/
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include "../include/my.h"
#include "../include/minishell.h"

void free_tokens(char **tokens)
{
    for (int i = 0; tokens[i]; i++) {
        free(tokens[i]);
    }
    free(tokens);
}

void print_tokens(char **tokens)
{
    if (tokens[0] == NULL)
        return;
    for (int i = 0; tokens[i]; i++) {
        my_putstr(tokens[i]);
        my_putchar('\n');
    }
}

int get_num_tokens(char **tokens)
{
    int i;

    for (i = 0; tokens[i] != NULL; i++);
    return i;
}

char **get_tokens(char *str)
{
    char num_tokens = 0;
    char **tokens = malloc(sizeof(char *) * MAX_TOKENS);
    char *token;

    token = strtok(str, " \t\n");
    while (token != NULL) {
        tokens[num_tokens] = token;
        num_tokens++;
        token = strtok(NULL, " \t\n");
    }
    tokens[num_tokens] = NULL;
    return tokens;
}
