# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: namichel <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/04 00:09:15 by namichel          #+#    #+#              #
#    Updated: 2025/05/29 21:14:37 by lviravon         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

DEFAULT = \033[0;39m
GRAY = \033[0;90m
RED = \033[0;91m
GREEN = \033[0;92m
YELLOW = \033[0;93m
BLUE = \033[0;94m
MAGENTA = \033[0;95m
CYAN = \033[0;96m
WHITE = \033[0;97m

PRINTF = printf
NAME	:= minishell

CC		:= gcc

SRC	:= ./GLOBAL/duplicate_env.c \
				./GLOBAL/free_utils.c \
				./GLOBAL/signal.c \
				./main.c \
				./BUILTIN/cd.c \
				./BUILTIN/cd_utils.c \
				./BUILTIN/echo.c \
				./BUILTIN/env.c \
				./BUILTIN/exit.c \
				./BUILTIN/export.c \
				./BUILTIN/export_eq_plus.c \
				./BUILTIN/export_the_void.c \
				./BUILTIN/export_utils.c \
				./BUILTIN/pwd.c \
				./BUILTIN/unset.c \
				./EXEC/exec.c \
				./EXEC/exec_builtin_or_not.c \
				./EXEC/exec_failure.c \
				./EXEC/exec_process.c \
				./EXEC/exec_process_utils.c \
				./EXEC/exec_setup.c \
				./PARSING/heredoc_utils.c \
				./PARSING/handle_cmd.c \
				./PARSING/file.c \
				./PARSING/args_cmd.c \
				./PARSING/utils.c \
				./PARSING/token_split.c \
				./PARSING/set_cmd_utils.c \
				./PARSING/set_cmd.c \
				./PARSING/path.c \
				./PARSING/parsing_utils.c \
				./PARSING/parsing.c \
				./PARSING/parse_space_utils.c \
				./PARSING/parse_space.c \
				./PARSING/parse_quote_utils.c \
				./PARSING/parse_quote.c \
				./PARSING/parse_exitval.c \
				./PARSING/parse_env_utils.c \
				./PARSING/parse_env.c \
				./PARSING/parse_cut_space_utils.c \
				./PARSING/parse_cut_space.c \
				./PARSING/heredoc.c 
OBJS := $(SRC:.c=.o)
CFLAGS := -Wall -Wextra -Werror -g -I -includes

LDFLAGS := -lreadline -lft -Llibft

LIBFT := ./libft/libft.a

#=================================={COUNT T .o}================================#

SRC_COUNT_TOT := 42 
ifeq ($(shell test $(SRC_COUNT_TOT) -le 0; echo $$?),0)
	SRC_COUNT_TOT := $(shell echo -n $(SRC) | wc -w)
endif

#================================={COUNT % .o}================================#

SRC_COUNT := 0
SRC_PCT = $(shell expr 100 \* $(SRC_COUNT) / $(SRC_COUNT_TOT))
SRCB_COUNT_TOT := 42 
ifeq ($(shell test $(SRCB_COUNT_TOT) -le 0; echo $$?),0)
	SRCB_COUNT_TOT := 100 
endif

#=============================={COUNT 1 by 1 .o}==============================#

SRC_LFT_COUNT := 0
SRC_LFT_COUNT_TOT := 100 
SRC_LFT_PCT = 100 

#==================================={RULES}===================================#

all: $(NAME) $(LIBFT)

$(LIBFT):
	@$(MAKE) bonus -C ./libft --silent

$(NAME): $(OBJS) $(LIBFT)
	@$(CC) $(OBJS) $(LDFLAGS) -o $(NAME)
	@$(PRINTF) "$(MAGENTA)\n                                   +++++++                +++++++\n"
	@$(PRINTF) "                              +++++++++++++++          +++++++++++++++\n"
	@$(PRINTF) "                       ++++++++++++++++++++++++++++++++++++++++++++++++++++++\n"
	@$(PRINTF) "                    ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n"
	@$(PRINTF) "                  ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n"
	@$(PRINTF) "               ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n"
	@$(PRINTF) "             ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n"
	@$(PRINTF) "           ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n"
	@$(PRINTF) "         +++++++++++++++++++++++++++++++++++-..........-+++++++++++++++++++++++++++++++++++\n"
	@$(PRINTF) "       +++++++++++++++++++++++++++:..............................:+++++++++++++++++++++++++++\n"
	@$(PRINTF) "     ++++++++++++++++++++++++=........................................=++++++++++++++++++++++++\n"
	@$(PRINTF) "    ++++++++++++++++++++++#...............GRRRRRRRRRRRRRRRRRR............#++++++++++++++++++++++\n"
	@$(PRINTF) "   ++++++++++++++++++#######............................................#######++++++++++++++++++\n"
	@$(PRINTF) "   ++++++++++++*###############......................................################++++++++++++\n"
	@$(PRINTF) "    +++++++++++++++++++++++++++++++++++++++++==------=*############################+++++++++++++\n"
	@$(PRINTF) "        ++++++++++++++++++++++++++++++++++++++++++++++++++#######################++++++++++++++\n"
	@$(PRINTF) "              ++++++++++++++++++++++++++++++++++++++++++++++++#################+++++++++++++++\n"
	@$(PRINTF) "                     +++++++++++++++++++++++++++++++++++++++++++++#########*+++++++++++++++++\n"
	@$(PRINTF) "                           ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n"
	@$(PRINTF) "                                +++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n"
	@$(PRINTF) "                                     ++++++++++++++++++++++++++++++++++++++++++++++++++\n"
	@$(PRINTF) "                                         ++++++++++++++++++++++++++++++++++++++++++++\n"
	@$(PRINTF) "                                            +++++++++++++++++++++++++++++++++++++++\n"
	@$(PRINTF) "                                                ++++++++++++++++++++++++++++++++\n"
	@$(PRINTF) "                                                   ++++++++++++++++++++++++++\n"
	@$(PRINTF) "                                                       +++++++++++++++++++\n"
	@$(PRINTF) "                                                            ++++++++\n"

%.o : %.c $(HEADER)
	@$(eval SRC_COUNT = $(shell expr $(SRC_COUNT) + 1))
	@$(PRINTF) "\r%100s\r[ %d/%d (%d%%) ] Compiling $(GREEN)Minishell $(BLUE)$<$(DEFAULT)..." "" $(SRC_COUNT) 42 $(SRC_PCT)
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJS)

fclean: clean
	@make fclean -C ./libft --silent
	@rm -f $(LIBFT)
	@rm -f $(NAME)

re: fclean all

.PHONY: clean fclean re
