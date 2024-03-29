/*
** EPITECH PROJECT, 2024
** B-PSU-200-LYN-2-1-minishell1-florian.reynaud
** File description:
** execute_command
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include "../include/my.h"
#include "../include/minishell.h"

static char *get_fullpath(char *path, char *command)
{
    char *full_path = malloc(MAX_INPUT_SIZE);

    full_path = my_strcpy(full_path, path);
    full_path = my_strcat(full_path, "/");
    full_path = my_strcat(full_path, command);
    return full_path;
}

char *get_path_env(char **env)
{
    for (int i = 0; env[i] != NULL; i++) {
        if (my_strncmp(env[i], "PATH=", 5) == 0)
            return my_strdup(env[i]);
    }
    return NULL;
}

char **get_paths(char **env)
{
    int num_paths = 0;
    char *path;
    char **paths;
    char *path_str = get_path_env(env);

    paths = malloc(sizeof(char *) * (my_count_char_in_str(':', path_str) + 4));
    path = strtok(path_str, ":=");
    while (path != NULL) {
        paths[num_paths] = path;
        num_paths++;
        path = strtok(NULL, ":=");
    }
    paths[num_paths] = NULL;
    return paths;
}

static int execute_command_step(char **args, char **env)
{
    char **paths = get_paths(env);
    char *full_path;

    for (int i = 1; paths[i] != NULL; i++) {
        full_path = get_fullpath(paths[i], args[0]);
        if (execve(full_path, args, env) == 0) {
            free(full_path);
            return 0;
        }
    }
    if (execve(args[0], args, env) == -1) {
        my_perror_command(args[0]);
        if (errno == ENOEXEC)
            my_putstr_error(" Wrong Architecture.");
        my_putstr("\n");
        exit(errno);
    }
    exit(1);
}

int execute_command(char **args, char **env)
{
    pid_t pid = fork();
    int return_value = 0;

    switch (pid) {
    case -1:
        perror("fork");
        return 1;
    case 0:
        return_value = execute_command_step(args, env);
        break;
    default:
        wait(&return_value);
    }
    if (return_value != 0)
        return_value = 1;
    return return_value;
}

int execute_command_pipe(char **args, char **env, int *pipefd)
{
    pid_t pid = fork();
    int return_value = 0;

    switch (pid) {
    case -1:
        perror("fork");
        return 1;
    case 0:
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);
        return_value = execute_command_step(args, env);
        break;
    default:
        wait(&return_value);
    }
    if (return_value != 0)
        return_value = 1;
    return return_value;
}

