# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: abel-hid <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/01/01 16:16:30 by abel-hid          #+#    #+#              #
#    Updated: 2026/12/02 12:00:00 by abel-hid         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# ---------------------------------------------------------------- programs --
SERVER			= server
CLIENT			= client
SERVER_BONUS	= server_bonus
CLIENT_BONUS	= client_bonus

# --------------------------------------------------------------- compiler --
CC				= cc
CFLAGS			= -Wall -Wextra -Werror
INCLUDES		= -I include
RM				= rm -rf

# ---------------------------------------------------------------- sources --
OBJ_DIR			= obj
HEADERS			= include/minitalk.h include/minitalk_bonus.h

UTILS_SRC		= src/utils.c
SERVER_SRC		= src/server.c $(UTILS_SRC)
CLIENT_SRC		= src/client.c $(UTILS_SRC)
SERVER_B_SRC	= bonus/server_bonus.c $(UTILS_SRC)
CLIENT_B_SRC	= bonus/client_bonus.c $(UTILS_SRC)

SERVER_OBJ		= $(SERVER_SRC:%.c=$(OBJ_DIR)/%.o)
CLIENT_OBJ		= $(CLIENT_SRC:%.c=$(OBJ_DIR)/%.o)
SERVER_B_OBJ	= $(SERVER_B_SRC:%.c=$(OBJ_DIR)/%.o)
CLIENT_B_OBJ	= $(CLIENT_B_SRC:%.c=$(OBJ_DIR)/%.o)

# ------------------------------------------------------------------ rules --
all: $(SERVER) $(CLIENT)

bonus: $(SERVER_BONUS) $(CLIENT_BONUS)

$(SERVER): $(SERVER_OBJ)
	$(CC) $(CFLAGS) $^ -o $@

$(CLIENT): $(CLIENT_OBJ)
	$(CC) $(CFLAGS) $^ -o $@

$(SERVER_BONUS): $(SERVER_B_OBJ)
	$(CC) $(CFLAGS) $^ -o $@

$(CLIENT_BONUS): $(CLIENT_B_OBJ)
	$(CC) $(CFLAGS) $^ -o $@

$(OBJ_DIR)/%.o: %.c $(HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) $(OBJ_DIR)

fclean: clean
	$(RM) $(SERVER) $(CLIENT) $(SERVER_BONUS) $(CLIENT_BONUS)

re: fclean all

.PHONY: all bonus clean fclean re
