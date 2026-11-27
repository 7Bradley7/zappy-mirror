##
## EPITECH PROJECT, 2024
## Zappy
## File description:
## Makefile
##

NAME = zappy_ai

SRC = src/main.py

all: $(NAME)

$(NAME) : $(SRC)
	cp $(SRC) $(NAME)
	chmod +x $(NAME)
	@mv $(NAME) ../

clean:
	$(RM) $(NAME)
	$(RM) *.pyc
	$(RM) *.pyo

fclean: clean
	${RM} ${NAME}

re : fclean all

.PHONY : all clean fclean re
