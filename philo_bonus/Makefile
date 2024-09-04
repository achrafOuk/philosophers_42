# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/08/25 10:54:32 by aoukouho          #+#    #+#              #
#    Updated: 2024/09/03 18:18:42 by aoukouho         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Wextra -Werror 

FILES = ft_atoi_bonus.c ft_error_bonus.c ft_usleep_bonus.c get_current_time_bonus.c main_bonus.c parse_and_init_bonus.c philos_bonus.c print_action_bonus.c routine_bonus.c semaphore_management.c simulation_bonus.c

OBJS = $(FILES:.c=.o)
NAME = philo_bonus
HEADER = philosophers_bonus.h

all: $(NAME) 

$(NAME): $(OBJS) $(HEADER) 
	@$(CC) $(OBJS) -o $(NAME) $(CFLAGS)
	@echo "compiling the bonus part"

%.o: %.c 
	@$(CC) $(CFLAGS) -c $< -o $@

re: fclean all

clean:
	@rm -rf $(OBJS) $(BONUS_OBJS)
	@echo "clean the objects files"

fclean: clean
	@rm -rf $(NAME) $(BONUS_NAME)
	@echo "clean the executable files"
