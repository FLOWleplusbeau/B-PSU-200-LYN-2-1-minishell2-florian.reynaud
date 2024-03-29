/*
** EPITECH PROJECT, 2024
** bsMinishell
** File description:
** minishell
*/

#ifndef MINISHELL_H_
    #define MINISHELL_H_

    #define MAX_INPUT_SIZE 1024
    #define MAX_TOKENS 64
    #define MAX_TOKEN_SIZE 64

typedef enum {
    COMMAND,
    PIPE,
    SEMICOLON,
    REDIRECTION_RIGTH,
    REDIRECTION_LEFT
} TokenType;

typedef struct {
    TokenType type;
    char *value;
} Token;

typedef struct ast_node {
    TokenType type;
    char *value;
    struct ast_node *left;
    struct ast_node *right;
} ast_node;

void ast_parse_semicolon(ast_node *node);
void ast_parse_pipe(ast_node *node);
void ast_parse_redirection_rigth(ast_node *node);
void ast_parse_redirection_left(ast_node *node);

ast_node *create_ast_node(TokenType type, char *value);
void free_ast_node(ast_node *node);
ast_node *build_ast(char *input);
int execute_ast_node(ast_node *node, char ***env);

void free_tokens(char **tokens);
void print_tokens(char **tokens);
char **get_tokens(char *str);
int get_num_tokens(char **tokens);
int execute_command(char **args, char **env);

int do_command(char *command, char ***env);
int execute_builtin_command(char **tokens, char ***env);
int builtin_exit(char **tokens, int num_tokens);
int builtin_cd(char **tokens, int num_tokens, char ***env);
int builtin_env(char **env);
void my_setenv(char ***env, char *env_name, char *env_value);
int builtin_setenv(char **tokens, int num_tokens, char ***env);
void my_unsetenv(char ***env, char *env_name);
int builtin_unsetenv(char **tokens, int num_tokens, char ***env);
int get_env_position(char **env, char *env_var);
char *get_env_value(char **env, char *env_var);
int get_nb_env_args(char **tokens);

void my_perror(char *str);
void my_perror_command(char *str);

int execute_command_pipe(char **args, char **env, int *pipefd);
int do_command_pipe(char *command, char ***env, int *pipefd);

#endif /* !MINISHELL_H_ */
