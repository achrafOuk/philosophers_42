/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/06 19:43:01 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 16:55:18 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

int	eating(t_philosopher *philo)
{
	t_data	*data;

	data = philo->data;
	sem_wait(data->forks_counter_sem);
	print_action(philo, TAKE_FORK);
	sem_wait(data->forks_counter_sem);
	print_action(philo, TAKE_FORK);
	print_action(philo, EAT);
	sem_wait(philo->meal_sem);
	philo->number_of_meals++;
	philo->last_meal = get_current_time(data->start);
	sem_post(philo->meal_sem);
	ft_usleep(data->time_to_eat);
	sem_post(data->forks_counter_sem);
	sem_post(data->forks_counter_sem);
	if (philo->number_of_meals == data->number_of_meals_to_eat)
		(sem_post(philo->meal_sem), exit(0));
	return (0);
}

int	sleeping(t_philosopher *philo)
{
	t_data	*data;

	data = philo->data;
	if (philo->number_of_meals == data->number_of_meals_to_eat)
		(printf("sleep\n"), exit(0));
	print_action(philo, SLEEP);
	ft_usleep(data->time_to_sleep);
	return (0);
}

int	thinking(t_philosopher *philo)
{
	t_data	*data;

	data = philo->data;
	if (philo->number_of_meals == data->number_of_meals_to_eat)
		(printf("think\n"), exit(0));
	print_action(philo, THINK);
	return (0);
}
