/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/06 15:54:56 by aoukouho          #+#    #+#             */
/*   Updated: 2024/09/02 13:21:45 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

void	*routine(void *arg)
{
	t_philosopher	*philo;

	philo = (t_philosopher *)arg;
	if (philo->philo_index % 2 == 0)
		ft_usleep(philo->data->time_to_eat / 2);
	while (1)
	{
		eating(philo);
		sleeping(philo);
		thinking(philo);
	}
	return (NULL);
}

void	*monitor(void *arg)
{
	t_philosopher	*philo;
	int				time;
	t_data			*data;

	philo = (t_philosopher *)arg;
	data = philo->data;
	while (1)
	{
		sem_wait(philo->meal_sem);
		time = get_current_time(data->start);
		if (time - philo->last_meal >= data->time_to_die)
		{
			print_action(philo, DIE);
			sem_post(philo->meal_sem);
			exit(SIGKILL);
		}
		sem_post(philo->meal_sem);
	}
	return (NULL);
}

void	kill_all_process(t_philosopher *philos, int n)
{
	if (n < 0)
		return ;
	if (n == 0)
		kill(philos[n].pid, SIGKILL);
	else
	{
		kill(philos[n].pid, SIGKILL);
		kill_all_process(philos, n - 1);
	}
}

int	wait_for_processes(t_philosopher *philos, t_data *data)
{
	int	status;
	int	i;

	i = 0;
	while (i < data->number_of_philos)
	{
		waitpid(-1, &status, 0);
		if (WEXITSTATUS(status) == SIGKILL)
		{
			kill_all_process(philos, data->number_of_philos - 1);
			close_semaphores(data);
			return (0);
		}
		i++;
	}
	return (0);
}

int	start_simulation(t_philosopher *philos)
{
	int		i;
	t_data	*data;

	i = -1;
	data = philos[0].data;
	while (++i < data->number_of_philos)
	{
		philos[i].pid = fork();
		if (philos[i].pid < 0)
			return (ft_error(NO_RESOURCE), exit(SIGKILL), 1);
		if (philos[i].pid == 0)
		{
			if (pthread_create(&philos[i].worker, NULL, routine, &philos[i]))
				exit(SIGKILL);
			if (pthread_create(&philos[i].monitor, NULL, monitor, &philos[i]))
				exit(SIGKILL);
			if (pthread_join(philos[i].worker, NULL))
				exit(SIGKILL);
			if (pthread_join(philos[i].monitor, NULL))
				exit(SIGKILL);
		}
	}
	wait_for_processes(philos, data);
	return (0);
}
