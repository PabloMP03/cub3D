# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/10 17:05:56 by pmunoz-p          #+#    #+#              #
#    Updated: 2025/12/11 18:12:35 by pmunoz-p         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3D
MLX_D = ./inc/minilibx_linux
MLX = $(MLX_D)/libmlx.a
LIBFT_D = ./inc/libft
LIBFT = $(LIBFT_D)/libft.a
SRC_D = ./src
INCS = ./inc

#source files
SRC = $(SRC_D)/main.c \
	$(SRC_D)/init.c \
	$(SRC_D)/events/events.c \
	$(SRC_D)/events/movement.c \
	$(SRC_D)/raycast/minimap.c \
	$(SRC_D)/raycast/render.c \
	$(SRC_D)/raycast/raycast_utils.c \
	$(SRC_D)/raycast/raycast.c \
	$(SRC_D)/parser/map_parser.c \
	$(SRC_D)/parser/validate_map.c \
	$(SRC_D)/parser/map_utils.c \
	$(SRC_D)/parser/parser.c \
	$(SRC_D)/parser/parser_utils.c \
	$(SRC_D)/parser/color_parser.c \
	$(SRC_D)/parser/texture_parser.c \
	$(SRC_D)/clean.c \
	$(SRC_D)/utils.c

CC = cc
CFLAGS = -Wall -Wextra -Werror -g
MLX_FLAGS = -L$(MLX_D) -lmlx -lXext -lX11 -lm
HEADER = -I$(INCS) -I$(SRC_D) -I$(MLX_D) -I$(LIBFT_D)
RM = rm -f
VAL = valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes

all: $(NAME) 

$(NAME): $(SRC) $(LIBFT) $(MLX)
	$(CC) $(CFLAGS) $(HEADER) $(SRC) $(LIBFT) $(MLX_FLAGS) -o $(NAME)
	@echo "Compilation completed"

$(LIBFT):
	@make -C $(LIBFT_D)	
	@echo "libft compilation completed"

$(MLX):
	@if [ ! -d "$(MLX_D)" ]; then \
	echo "Cloning MiniLibX..."; \
	git clone https://github.com/42Paris/minilibx-linux.git $(MLX_D); \
	fi
	@$(MAKE) -C $(MLX_D)

val: all
	@$(VAL) ./$(NAME)

#remove .o
clean:
	@make clean -C $(LIBFT_D)
	@make clean -C $(MLX_D)
	@echo "Objects removed successfully"

#clean and remove
fclean: clean
	@$(RM) $(NAME) $(NAME_BONUS) $(MLX)
	@make fclean -C $(LIBFT_D)
	@rm -rf $(MLX_D)
	@echo "Program removed successfully"

#remake
re: fclean
	make all
	@echo "Re-compile was successful"

#Phony targets to avoid clashes
.PHONY: all clean fclean re help
