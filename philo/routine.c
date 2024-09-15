/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 16:00:41 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 16:11:49 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	eating(t_philosopher *philo)
{
	t_data	*data;

	data = philo->data;
	if (take_fork(philo, data))
		return (1);
	if (get_sim_state(data))
		return (put_forks(philo, 1, 1), 1);
	pthread_mutex_lock(&philo->last_meal_lock);
	philo->last_meal = get_current_time(data->start);
	pthread_mutex_unlock(&philo->last_meal_lock);
	if (get_sim_state(data))
		return (put_forks(philo, 1, 1), 1);
	pthread_mutex_lock(&philo->meal_count_lock);
	philo->number_of_meals++;
	pthread_mutex_unlock(&philo->meal_count_lock);
	print_action(philo, EAT);
	ft_usleep(data, data->time_to_eat);
	pthread_mutex_unlock(philo->right_fork_lock);
	pthread_mutex_unlock(philo->left_fork_lock);
	return (0);
}

int	sleeping(t_philosopher *philo)
{
	t_data	*data;

	data = philo->data;
	if (get_sim_state(data))
		return (1);
	print_action(philo, SLEEP);
	ft_usleep(data, data->time_to_sleep);
	return (0);
}

int	thinking(t_philosopher *philo)
{
	t_data	*data;

	data = philo->data;
	if (get_sim_state(data))
		return (1);
	print_action(philo, THINK);
	return (0);
}

void	*routine(void *arg)
{
	t_philosopher	*philo;

	philo = (t_philosopher *)arg;
	if (philo->philo_index % 2 == 0)
		ft_usleep(philo->data, philo->data->time_to_eat);
	while (1)
	{
		if (eating(philo) || sleeping(philo) || thinking(philo))
			break ;
	}
	return (NULL);
}
