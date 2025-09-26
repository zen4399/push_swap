# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/28 00:55:30 by izen              #+#    #+#              #
#    Updated: 2025/09/23 16:40:49 by izen             ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror -g 
INCLUDES = -Iincludes -Ift_printf

SRCDIR = srcs
OBJDIR = objs
FTPRINTF_DIR = ft_printf

SOURCES = main.c stack.c stack_core.c parser.c validation.c push_swap.c utils.c swap_ops.c push_ops.c rotate_ops.c reverse_rotate_ops.c compress.c radix.c sort_small.c
SRCS = $(addprefix $(SRCDIR)/, $(SOURCES))
OBJS = $(SRCS:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

LIBFTPRINTF = $(FTPRINTF_DIR)/libftprintf.a

all: $(NAME)

$(NAME): $(OBJS) $(LIBFTPRINTF)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFTPRINTF) -o $(NAME)

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(LIBFTPRINTF):
	make -C $(FTPRINTF_DIR)

clean:
	rm -rf $(OBJDIR)
	make -C $(FTPRINTF_DIR) clean

fclean: clean
	rm -f $(NAME)
	make -C $(FTPRINTF_DIR) fclean

re: fclean all

.PHONY: all clean fclean re