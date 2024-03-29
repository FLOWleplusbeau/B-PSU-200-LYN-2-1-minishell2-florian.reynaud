##
## EPITECH PROJECT, 2023
## B-MUL-100-LYN-1-1-myhunter-florian.reynaud
## File description:
## Makefile
##

SRC	=	src/main.c	\
		src/tokens.c	\
		src/do_command.c	\
		src/execute_command.c	\
		src/builtin_command/builtin_command.c	\
		src/builtin_command/cd.c	\
		src/builtin_command/exit.c	\
		src/builtin_command/env.c	\
		src/builtin_command/setenv.c	\
		src/builtin_command/unsetenv.c	\
		src/my_perror.c	\
		src/ast/ast.c	\
		src/ast/parse.c	\
		src/ast/ast_execute.c	\


NAME = mysh

LIB_SRC	= 	$(wildcard	lib/my/*.c)

LIB_OBJ	=	$(LIB_SRC:.c=.o)

LIB_NAME	=	libmy.a

LIB_FLAG	=	-L./ -lmy

all:	make_lib	compile

make_lib:	$(LIB_OBJ)
	ar	rc	$(LIB_NAME)	lib/my/*.o

compile:
	gcc -o $(NAME) $(SRC) $(LIB_FLAG) -g3

clean:
	rm -f $(LIB_OBJ)

fclean: clean
	rm -f $(LIB_NAME) $(NAME)

re:	fclean	all
