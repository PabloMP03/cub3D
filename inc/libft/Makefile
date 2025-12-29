# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: pmunoz-p <pmunoz-p@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/25 12:13:34 by pmunoz-p          #+#    #+#              #
#    Updated: 2025/11/05 16:05:51 by pmunoz-p         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libft.a

HEAD = ./libft.h
BSC = ./basic
DPR = ./dprintf
EXT = ./extras
GNL = ./gnl
PRF = ./printf

# source files
SRC = $(addprefix $(BSC)/, ft_isalpha.c ft_isdigit.c ft_isalnum.c \
		ft_isascii.c ft_isprint.c ft_strlen.c ft_memset.c ft_bzero.c \
		ft_memcpy.c ft_memmove.c ft_strlcpy.c ft_strlcat.c ft_toupper.c \
		ft_strnstr.c ft_atoi.c ft_calloc.c ft_strdup.c ft_substr.c ft_strjoin.c \
		ft_tolower.c ft_strchr.c ft_strrchr.c ft_strncmp.c ft_memchr.c ft_memcmp.c \
		ft_putendl_fd.c ft_putnbr_fd.c ft_strtrim.c ft_split.c \
		ft_itoa.c ft_strmapi.c ft_striteri.c ft_putchar_fd.c ft_putstr_fd.c \
		ft_lstnew_bonus.c ft_lstadd_front_bonus.c ft_lstsize_bonus.c \
		ft_lstlast_bonus.c ft_lstadd_back_bonus.c ft_lstdelone_bonus.c \
		ft_lstclear_bonus.c ft_lstiter_bonus.c ft_lstmap_bonus.c)

EXT_SRC = $(addprefix $(EXT)/, free_arrays.c free_matrix.c errors.c \
			close_pipe.c ft_atoi_base.c ft_is_space.c ft_atol.c \
			ft_is_directory.c ft_str_isalnum.c ft_max.c)

PRF_SRC = $(addprefix $(PRF)/, ft_printf.c ft_printf_utils.c \
			ft_hex_utils.c)

GNL_SRC = $(addprefix $(GNL)/, get_next_line.c get_next_line_utils.c \
			get_next_line_bonus.c get_next_line_utils_bonus.c)

DPR_SRC = $(addprefix $(DPR)/, ft_printfd.c ft_printfd_utils.c \
				ft_hex_utils.c)

# object files
OBJ = $(SRC:.c=.o)
EXT_OBJ = $(EXT_SRC:.c=.o)
PRF_OBJ = $(PRF_SRC:.c=.o)
GNL_OBJ = $(GNL_SRC:.c=.o)
DPR_OBJ = $(DPR_SRC:.c=.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror -g
RM = rm -f
AR = ar rcs

all: $(NAME)

# compile the lib
$(NAME): $(OBJ) $(EXT_OBJ) $(PRF_OBJ) $(GNL_OBJ) $(DPR_OBJ)
	@$(AR) $(NAME) $(OBJ) $(EXT_OBJ) $(PRF_OBJ) $(GNL_OBJ) $(DPR_OBJ)
	@echo "Compilation completed"

# compile .o files
%.o: %.c $(HEAD)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "Compiling..."

# remove .o
clean:
	@$(RM) $(OBJ) $(EXT_OBJ) $(PRF_OBJ) $(GNL_OBJ) $(DPR_OBJ)
	@echo "Objects removed successfully"

# clean and remove
fclean: clean
	@$(RM) $(NAME)
	@echo "Program removed successfully"
	
# remake
re: fclean all
	@echo "Re-compile was successful"

# Phony targets
.PHONY: all clean fclean re help
