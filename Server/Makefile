##
## EPITECH PROJECT, 2024
## Zappy
## File description:
## Makefile
##

NAME = zappy_server

LIB		=	lib/count_elements_arr.c	\
			lib/str_tok_word_array.c	\
			lib/display_array.c	\
			lib/player_linked_list.c	\
			lib/teams_linked_list.c	\
			lib/queue_linked_list.c

AICMDS	=	src/ai_commands/forward.c	\
			src/ai_commands/right.c		\
			src/ai_commands/left.c		\
			src/ai_commands/inventory.c	\
			src/ai_commands/broadcast.c	\
			src/ai_commands/connect_nbr.c	\
			src/ai_commands/eject.c	\
			src/ai_commands/incantation.c	\
			src/ai_commands/fork_command.c	\
			src/ai_commands/set_objects_down_command.c	\
			src/ai_commands/take_objects_command.c	\
			src/ai_commands/look_around.c	\

GUICMDS	=	src/gui_commands/bct_commands.c	\
			src/gui_commands/msz_command.c	\
			src/gui_commands/ebo_command.c	\
			src/gui_commands/edi_command.c	\
			src/gui_commands/enw_command.c	\
			src/gui_commands/pbc_command.c	\
			src/gui_commands/pdi_command.c	\
			src/gui_commands/pdr_command.c	\
			src/gui_commands/pex_command.c	\
			src/gui_commands/pfk_command.c	\
			src/gui_commands/pgt_command.c	\
			src/gui_commands/pic_command.c	\
			src/gui_commands/pie_command.c	\
			src/gui_commands/pin_command.c	\
			src/gui_commands/plv_command.c	\
			src/gui_commands/pnw_command.c	\
			src/gui_commands/ppo_command.c	\
			src/gui_commands/seg_command.c	\
			src/gui_commands/smg_command.c	\
			src/gui_commands/spb_command.c	\
			src/gui_commands/suc_command.c	\
			src/gui_commands/tna_command.c	\
			src/gui_commands/command_bct_tile.c	\
			src/gui_commands/check_commands.c	\
			src/gui_commands/lib/count_nb.c	\
			src/gui_commands/lib/convert_int_to_str.c	\

SRC		=	src/main.c	\
			src/server.c	\
			src/map.c	\
			src/handle_client.c	\
			src/handle_events.c	\
			src/handle_commands.c	\
			src/handle_time.c	\
			src/params_management.c	\
			src/handle_execution.c	\
			src/handle_win_lose.c	\
			$(GUICMDS)	\
			$(AICMDS)

OBJ =           $(SRC:.c=.o) $(LIB:.c=.o)

CFLAGS = -Wall -Wextra $(INCLUDE)

INCLUDE	=	-I../include/ -I../../../include/

all: $(NAME)

RACINE	=	../

$(NAME) : $(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(CFLAGS)
	@mv $(NAME) $(RACINE)

clean :
	$(RM) $(OBJ)

fclean	:	clean
	$(RM) $(NAME)
	$(RM) *.gcda
	$(RM) *.gcno
	$(RM) vgcore*
	$(RM) coding-style-reports.log

debug: CFLAGS += -g3
debug: re

re : fclean all

.PHONY : all clean fclean re
