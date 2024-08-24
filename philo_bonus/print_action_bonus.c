/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_action_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 16:52:42 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 16:54:08 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

static void	set_action_msg(char **action_msg, t_action action)
{
	if (action == TAKE_FORK)
		*action_msg = "%lld %d has taken a fork\n";
	else if (action == EAT)
		*action_msg = "%lld %d is eating\n";
	else if (action == SLEEP)
		*action_msg = "%lld %d is sleeping\n";
	else if (action == THINK)
		*action_msg = "%lld %d is thinking\n";
	else if (action == DIE)
		*action_msg = "%lld %d died\n";
}

void	print_action(t_philosopher *philo, t_action action)
{
	long long			current_time;
	t_data				*data;
	char				*action_msg;

	data = philo->data;
	current_time = get_current_time(data->start);
	set_action_msg(&action_msg, action);
	sem_wait(data->print_sem);
	printf(action_msg, current_time, philo->philo_index);
	if (action != DIE)
		sem_post(data->print_sem);
}
