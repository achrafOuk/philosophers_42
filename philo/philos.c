/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philos.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 15:49:35 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 15:52:53 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	assign_forks(t_philosopher *philos, t_philosopher *philo, t_data *data)
{
	int	philo_index;

	philo_index = philo->philo_index;
	philo->right_fork_lock = &philo->fork;
	if (data->number_of_philos == 1)
	{
		philo->left_fork_lock = NULL;
		return ;
	}
	if (philo_index == data->number_of_philos)
		philo_index = 0;
	philo->left_fork_lock = &philos[philo_index].fork;
}

int	init_philo_mutexes(t_philosopher *philo)
{
	if (pthread_mutex_init(&philo->last_meal_lock, NULL) != 0)
		return (0);
	if (pthread_mutex_init(&philo->meal_count_lock, NULL) != 0)
		return (0);
	if (pthread_mutex_init(&philo->fork, NULL) != 0)
		return (0);
	return (1);
}

void	init_philo(t_philosopher *philo, int index, t_data *data)
{
	memset(philo, 0, sizeof(t_philosopher));
	philo->philo_index = index + 1;
	philo->data = data;
}

int	create_philosopher_threads(t_philosopher *philos, t_data *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_philos)
	{
		assign_forks(philos, &philos[i], data);
		if (pthread_create(&philos[i].worker, NULL, routine, &philos[i]) != 0)
			return (0);
		i++;
	}
	if (pthread_create(&data->monitor, NULL, monitor, &philos) != 0)
		return (0);
	i = 0;
	while (i < data->number_of_philos)
	{
		if (pthread_join(philos[i].worker, NULL) != 0)
			return (0);
		i++;
	}
	if (pthread_join(data->monitor, NULL) != 0)
		return (0);
	return (1);
}

int	create_philosophers(t_philosopher *philos, t_data *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_philos)
	{
		init_philo(&philos[i], i, data);
		if (!init_philo_mutexes(&philos[i]))
			return (0);
		i++;
	}
	return (create_philosopher_threads(philos, data));
}
