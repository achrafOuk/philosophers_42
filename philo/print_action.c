/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_action.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 15:53:51 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 15:56:12 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static const char	*get_action_msg(t_action action)
{
	if (action == TAKE_FORK)
		return ("%lld %d has taken a fork\n");
	else if (action == EAT)
		return ("%lld %d is eating\n");
	else if (action == SLEEP)
		return ("%lld %d is sleeping\n");
	else if (action == THINK)
		return ("%lld %d is thinking\n");
	else if (action == DIE)
		return ("%lld %d died\n");
	return (NULL);
}

static void	print_message(const char *msg, long long time, int philo_index)
{
	printf(msg, time, philo_index);
}

void	print_action(t_philosopher *philo, t_action action)
{
	long long		current_time;
	t_data			*data;
	const char		*action_msg;

	data = philo->data;
	current_time = get_current_time(data->start);
	action_msg = get_action_msg(action);
	pthread_mutex_lock(&data->print_lock);
	print_message(action_msg, current_time, philo->philo_index);
	if (action != DIE)
		pthread_mutex_unlock(&data->print_lock);
}
