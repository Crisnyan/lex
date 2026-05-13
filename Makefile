NAME = ft_lex
SRC = parse.c 
OBJ = $(SRC:%.c=%.o)
CC = clang
CFLAGS = -Wall -Werror -Wextra -O3
all: $(NAME)

libl:
	make -C libl

$(NAME): $(OBJ) $(INCLUDE) Makefile 
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o:%.c Makefile
	${CC} $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJS)

fclean: clean
	$(RM) $(NAME)
	make fclean -C libl

good: all clean

re: fclean all

.PHONY: all clean fclean re libl good
