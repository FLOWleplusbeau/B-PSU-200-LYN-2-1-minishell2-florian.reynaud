/*
** EPITECH PROJECT, 2024
** B-PSU-200-LYN-2-1-minishell1-florian.reynaud
** File description:
** cd
*/
#include <linux/limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "../../include/my.h"
#include "../../include/minishell.h"

static int cd_home(char **tokens, char ***env)
{
    char *home_path = get_env_value(*env, "HOME");
    char *oldpwd = malloc(PATH_MAX);
    char *newpwd = malloc(PATH_MAX);

    getcwd(oldpwd, PATH_MAX);
    if (home_path == NULL) {
        my_perror("");
        return 1;
    }
    if (chdir(home_path) == -1) {
        return 1;
    }
    my_setenv(env, "OLDPWD", oldpwd);
    getcwd(newpwd, PATH_MAX);
    my_setenv(env, "PWD", newpwd);
    return 0;
}

static int cd_minus(char **tokens, char ***env)
{
    char *old_path = get_env_value(*env, "OLDPWD");
    char *oldpwd = malloc(PATH_MAX);
    char *newpwd = malloc(PATH_MAX);

    getcwd(oldpwd, PATH_MAX);
    if (old_path == NULL) {
        return 1;
    }
    if (chdir(old_path) == -1) {
        return 1;
    }
    my_setenv(env, "OLDPWD", oldpwd);
    getcwd(newpwd, PATH_MAX);
    my_setenv(env, "PWD", newpwd);
    return 0;
}

static int cd_basic(char **tokens, char ***env)
{
    char *oldpwd = malloc(PATH_MAX);
    char *newpwd = malloc(PATH_MAX);

    getcwd(oldpwd, PATH_MAX);
    if (chdir(tokens[1]) == -1) {
        my_perror(tokens[1]);
        my_putstr_error("\n");
        return 1;
    }
    my_setenv(env, "OLDPWD", oldpwd);
    getcwd(newpwd, PATH_MAX);
    my_setenv(env, "PWD", newpwd);
    return 0;
}

int builtin_cd(char **tokens, int num_tokens, char ***env)
{
    switch (num_tokens){
    case 1:
        return 1;
    case 2:
        if (my_strcmp(tokens[1], "~") == 0)
            return cd_home(tokens, env);
        if (my_strcmp(tokens[1], "-") == 0)
            return cd_minus(tokens, env);
        return cd_basic(tokens, env);
    default:
        my_putstr_error("cd: Trop d'arguments.\n");
        return 1;
    }
}
