/*
** EPITECH PROJECT, 2024
** B-PSU-200-LYN-2-1-minishell1-florian.reynaud
** File description:
** exit
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "../../include/my.h"
#include "../../include/minishell.h"


int builtin_exit(char **tokens, int num_tokens)
{
    switch (num_tokens) {
    case 1:
        exit(0);
    case 2:
        if (my_str_isnum(tokens[1]))
            exit(my_getnbr(tokens[1]));
        if (my_char_isnum(tokens[1][0])) {
            my_putstr_error("exit: Badly formed number.\n");
            exit(1);
        }
        my_putstr_error("exit: Expression Syntax.\n");
        exit(1);
    default:
        return 1;
    }
}
