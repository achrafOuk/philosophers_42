/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 14:08:58 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 14:55:31 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	is_philo_dead(t_philosopher *philo, t_data *data)
{
	int	current_time;
	int	is_dead;

	pthread_mutex_lock(&philo->last_meal_lock);
	current_time = get_current_time(data->start);
	is_dead = (current_time - philo->last_meal >= data->time_to_die);
	pthread_mutex_unlock(&philo->last_meal_lock);
	return (is_dead);
}

int	is_philo_full(t_philosopher *philo, t_data *data)
{
	int	is_full;

	if (data->number_of_meals_to_eat == -1)
		return (0);
	pthread_mutex_lock(&philo->meal_count_lock);
	is_full = (philo->number_of_meals >= data->number_of_meals_to_eat);
	pthread_mutex_unlock(&philo->meal_count_lock);
	return (is_full);
}

t_bool	get_philo_status(t_philosopher *philo, t_data *data, int *is_full_count)
{
	if (is_philo_full(philo, data))
		(*is_full_count)++;
	if (*is_full_count == data->number_of_philos)
	{
		pthread_mutex_lock(&data->sim_state_lock);
		data->is_sim_end = TRUE;
		pthread_mutex_unlock(&data->sim_state_lock);
		return (TRUE);
	}
	if (is_philo_dead(philo, data))
	{
		print_action(philo, DIE);
		pthread_mutex_lock(&data->sim_state_lock);
		data->is_sim_end = TRUE;
		pthread_mutex_unlock(&data->sim_state_lock);
		return (TRUE);
	}
	return (FALSE);
}

t_bool	monitor_philo(t_philosopher *philos, t_data *data)
{
	int	i;
	int	is_full_count;

	i = 0;
	is_full_count = 0;
	while (i < data->number_of_philos)
	{
		if (get_philo_status(&philos[i], data, &is_full_count))
			return (TRUE);
		i++;
	}
	return (FALSE);
}

void	*monitor(void *arg)
{
	t_philosopher	*philos;
	t_data			*data;

	philos = *(t_philosopher **)arg;
	data = philos->data;
	while (1)
	{
		if (monitor_philo(philos, data))
			return (NULL);
	}
	return (NULL);
}
