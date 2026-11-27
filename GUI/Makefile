##
## EPITECH PROJECT, 2024
## Zappy
## File description:
## Makefile
##

CC    = g++

SRC    =	src/Button.cpp	\
			src/Text.cpp	\
			src/Core.cpp	\
			src/Encapsulation.cpp	\
			src/HandleCommands.cpp	\
			src/Communicate.cpp	\
			src/Game.cpp	\
			src/Cube.cpp	\
			src/Menu.cpp	\
			src/main.cpp

CFLAGS += -Wall -Wextra -std=c++20 -Werror -g3

CPPFLAGS += -iquote ./include -std=c++20 -g3 -L./raylib/src -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -I raylib/src

OBJ = $(SRC:.cpp=.o)

NAME    =    zappy_gui

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(CFLAGS) $(CPPFLAGS)
clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all