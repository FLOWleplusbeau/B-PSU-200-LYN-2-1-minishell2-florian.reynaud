<div align="center">

# Minishell 2
### Epitech - Unix System Programming | Year 1

![Language](https://img.shields.io/badge/language-C-blue?style=for-the-badge)
![Year](https://img.shields.io/badge/year-2024-lightgrey?style=for-the-badge)
![Grade](https://img.shields.io/badge/grade-34%2F49_tests-yellow?style=for-the-badge)

</div>

Minishell 1 extended with pipes, semicolons, and redirections. The main architectural change is replacing the flat token array with an AST — the input line is parsed into a binary tree before any execution happens.

## New features over Minishell 1

- `cmd1 | cmd2` — pipe: stdout of left command wired to stdin of right command
- `cmd1 ; cmd2` — semicolon: run left, then run right unconditionally
- `cmd > file` — redirect stdout to file
- `cmd < file` — redirect stdin from file

## Architecture

```
src/
  main.c                     REPL loop
  ast/
    ast.c                    node creation, tree construction, free
    parse.c                  recursive parsers for each operator
    ast_execute.c            tree traversal and dispatch
  do_command.c               tokenize and execute a single command string
  execute_command.c          fork + execve, PATH resolution
  builtin_command/           same builtins as minishell1
  tokens.c                   strtok-based tokenizer
```

## How the AST works

Every input line starts as a single `COMMAND` node holding the raw string. Four passes run in sequence — semicolon, pipe, `>`, `<` — each scanning the string for its operator and splitting the node into left/right children when found. Passes recurse into child nodes, so nested operators get handled at each level.

Execution traverses the tree recursively. A `SEMICOLON` node runs left then right. A `PIPE` node creates a `pipe(2)`, runs the left command with its stdout wired to the write end, then `dup2`s the read end onto stdin before running the right subtree. `COMMAND` nodes are tokenized and dispatched to builtins or `execve`.

## Building

```bash
make
./minishell
```

## A few things worth noting

The parser scans left-to-right and takes the last occurrence of each operator in a node's value string. This means `a ; b ; c` gets parsed as `(a ; b) ; c` — left-associative, which is correct for semicolons but can go wrong for more complex nesting.

Redirections (`>` and `<`) are parsed in the AST but the execution path for them wasn't fully wired up, which accounts for the 0% on the setenv category and some of the advanced test failures. Pipes worked for basic cases (100% on separators) but crashed on some edge cases involving complex pipelines.

---

Built as part of my Epitech curriculum (Promo 2028).
Check the rest of my projects at [github.com/FLOWleplusbeau](https://github.com/FLOWleplusbeau).
