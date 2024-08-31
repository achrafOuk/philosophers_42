# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/08/25 10:55:04 by aoukouho          #+#    #+#              #
#    Updated: 2024/08/25 11:10:12 by aoukouho         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Wextra -Werror -g #-fsanitize=thread -g

FILES = atoi.c forks.c free_resources.c ft_error.c ft_usleep.c get_current_time.c get_sim_state.c main.c monitor.c parse_and_init.c philos.c print_action.c routine.c

OBJS = $(FILES:.c=.o)
NAME = philo
HEADER = philosophers.h

all: $(NAME) 

$(NAME): $(OBJS) $(HEADER) 
	@$(CC) $(OBJS) -o $(NAME) $(CFLAGS)
	@echo "compiling the mandatory part"

%.o: %.c 
	@$(CC) $(CFLAGS) -c $< -o $@

re: fclean all

clean:
	@rm -rf $(OBJS) 
	@echo "clean the objects files"

fclean: clean
	@rm -rf $(NAME) 
	@echo "clean the executable files"
