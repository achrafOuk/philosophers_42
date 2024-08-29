/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   forks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 13:13:25 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 16:16:15 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	take_fork(t_philosopher *philo, t_data *data)
{
	if (get_sim_state(data))
		return (1);
	pthread_mutex_lock(philo->right_fork_lock);
	if (get_sim_state(data))
		return (pthread_mutex_unlock(philo->right_fork_lock), 1);
	print_action(philo, TAKE_FORK);
	if (data->number_of_philos == 1)
		return (pthread_mutex_unlock(philo->right_fork_lock), 1);
	pthread_mutex_lock(philo->left_fork_lock);
	if (get_sim_state(data))
	{
		pthread_mutex_unlock(philo->right_fork_lock);
		pthread_mutex_unlock(philo->left_fork_lock);
		return (1);
	}
	print_action(philo, TAKE_FORK);
	return (0);
}
