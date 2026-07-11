# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/01/06 13:38:17 by mlaurent          #+#    #+#              #
#    Updated: 2025/03/11 17:22:32 by mlaurent         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = fdf

CC = cc
CFLAGS = -Wall -Wextra -Werror -g -Iinclude -I$(SRC_DIR) -O3
LDFLAGS = -L$(MLX_DIR) -lmlx_Linux -lX11 -lXext -lm

LIBFT_DIR = Libft
SRC_DIR = Src
OBJ_DIR = obj
MLX_DIR = mlx_linux

VPATH = SRC_DIR 

SRC_FILES = main.c \
			init.c \
			line.c \
			map.c \
			utils.c 

CFLAGS += -I $(LIBFT_DIR)
CFLAGS += -I $(MLX_DIR)

OBJ_FILES = $(SRC_FILES:%.c=$(OBJ_DIR)/%.o)

LIBFT = $(LIBFT_DIR)/libft.a
MLX = $(MLX_DIR)/libmlx_Linux.a

MAKE_SUB = make --no-print-directory -C

all: $(LIBFT) $(MLX) $(NAME)

$(MLX):
	$(MAKE_SUB) $(MLX_DIR)

$(LIBFT):
	$(MAKE_SUB) $(LIBFT_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJ_FILES) $(LIBFT) $(MLX)
	$(CC) $(CFLAGS) $(OBJ_FILES) $(LIBFT) $(LDFLAGS) -o $@

clean:
	$(MAKE_SUB) $(LIBFT_DIR) clean
	$(MAKE_SUB) $(MLX_DIR) clean
	rm -rf $(OBJ_DIR)

fclean: clean
	$(MAKE_SUB) $(LIBFT_DIR) fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re