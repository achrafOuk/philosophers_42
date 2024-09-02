/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers_bonus.h                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 17:11:18 by aoukouho          #+#    #+#             */
/*   Updated: 2024/09/02 13:18:11 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_BONUS_H
# define PHILOSOPHERS_BONUS_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>
# include <string.h>
# include <limits.h>
# include <semaphore.h>
# include <fcntl.h>
# include <signal.h>
# include <sys/fcntl.h>
# include <sys/signal.h>
# include <sys/wait.h>

# define STDERR 2
# define SUCCESS 0
# define ERROR 1
# define EXIT_SUCCESS 0
# define EXIT_ERROR 1

# define USAGE "enter valid arguments: \n usage: number_of_philos time_to_die \
time_to_eat time_to_sleep [optional:meals_to_eat]\n"

# define PHILOS_NUMBER "number_of_philosophers"
# define DIE_TIME "number_of_philosophers"
# define EAT_TIME "number_of_philosophers"
# define SLEEP_TIME "number_of_philosophers"
# define MEALS_COUNT "number_of_philosophers"
# define ERR_MALLOC "error: Could not allocate memory.\n"
# define ERR_SEM_CREATE "error: Could not create the semaphore\n"
# define NO_RESOURCE "error: No resource to create the process\n"
# define PHILO_LIMIT "you pass the limit of the number of philos\n"

typedef enum e_bool
{
	FALSE = 0,
	TRUE = 1
}	t_bool;

typedef enum e_action
{
	TAKE_FORK = 1,
	EAT = 2,
	SLEEP = 3,
	THINK = 4,
	DIE = 5
}	t_action;

typedef struct s_data
{
	int				number_of_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				number_of_meals_to_eat;
	sem_t			*sim_state_sem;
	sem_t			*print_sem;
	sem_t			*forks_counter_sem;
	struct timeval	start;
}	t_data;

typedef struct s_philosopher
{
	pid_t		pid;
	int			philo_index;
	long long	last_meal;
	int			number_of_meals;
	sem_t		*meal_sem;
	pthread_t	monitor;
	pthread_t	worker;
	t_data		*data;
}	t_philosopher;

int			ft_error(char *str);
int			init_semaphores(t_data *data, t_philosopher *philos);
void		close_semaphores(t_data *data);
int			ft_atoi(const char *str);
int			parser_and_init(int argc, char **argv, t_data *data);
int			start_simulation(t_philosopher *philos);
int			eating(t_philosopher *philos);
int			get_sim_state(t_data *data);
void		create_philosophers(t_philosopher *philos, t_data *data);
int			sleeping(t_philosopher *philos);
int			thinking(t_philosopher *philos);
void		ft_usleep(long usec);
long long	get_current_time(struct timeval start);
void		print_action(t_philosopher *philo, t_action action);

#endif
