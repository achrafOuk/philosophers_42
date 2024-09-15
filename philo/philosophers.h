/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 15:53:25 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 16:15:14 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# define STDERR 2
# define SUCCESS 0
# define ERROR 1
# define USAGE "enter valid arguments: \nusage: number_of_philos \
time_to_die time_to_eat time_to_sleep [optional: meals_to_eat]\n"

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>
# include <string.h>
# include <limits.h>

# define NO_TIME_ACCESS_ERR "You don't have access to time"

typedef enum u_bool
{
	FALSE = 0,
	TRUE = 1
}	t_bool;

typedef enum u_fork
{
	TAKE_LEFT = 0,
	TAKE_RIGHT = 1
}	t_fork;

typedef enum u_action
{
	TAKE_FORK = 1,
	EAT = 2,
	SLEEP = 3,
	THINK = 4,
	DIE = 5,
}	t_action;

typedef struct u_data
{
	int				number_of_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				number_of_meals_to_eat;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	sim_state_lock;
	struct timeval	start;
	t_bool			is_sim_end;
	pthread_t		monitor;
}	t_data;

typedef struct u_philosopher
{
	pthread_t		worker;
	int				philo_index;
	long long		last_meal;
	int				number_of_meals;
	pthread_mutex_t	fork;
	pthread_mutex_t	*right_fork_lock;
	pthread_mutex_t	*left_fork_lock;
	pthread_mutex_t	last_meal_lock;
	pthread_mutex_t	meal_count_lock;
	t_data			*data;
}	t_philosopher;

int			parser_and_init(int argc, char **argv, t_data *data);
int			free_resource(t_data *data, t_philosopher *philos,
				int is_error);
int			create_philosophers(t_philosopher *philos, t_data *data);
int			join_philos(t_philosopher *philos, int philos_counter);
void		*routine(void *arg);
long long	get_current_time(struct timeval start);
void		print_action(t_philosopher *philo, t_action action);
void		ft_usleep(t_data	*data, long usec);
void		set_forks(t_philosopher *philo);
int			get_sim_state(t_data *data);
void		*monitor(void *data);
int			ft_atoi(const char *str);
void		ft_error(char *s);
void		free_program_mutex(t_data *data);
int			take_fork(t_philosopher *philo, t_data *data);
void		put_forks(t_philosopher *philo, int put_right, int put_left);

#endif
