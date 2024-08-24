/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   semaphore_management.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/05 16:27:58 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 17:01:08 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

void	unlink_semaphores(void)
{
	sem_unlink("print_sem");
	sem_unlink("sim_state_sem");
	sem_unlink("forks_counter_sem");
	sem_unlink("meal_sem");
}

int	init_semaphores(t_data *data, t_philosopher *philos)
{
	int	i;

	i = -1;
	unlink_semaphores();
	data->print_sem = sem_open("print_sem", O_CREAT, 0644, 1);
	if (data->print_sem == SEM_FAILED)
		return (ft_error(ERR_SEM_CREATE), EXIT_FAILURE);
	data->sim_state_sem = sem_open("sim_state_sem", O_CREAT, 0644, 1);
	if (data->sim_state_sem == SEM_FAILED)
		return (close_semaphores(data), ft_error(ERR_SEM_CREATE));
	data->forks_counter_sem = sem_open("forks_counter_sem", O_CREAT,
			0644, data->number_of_philos);
	if (data->forks_counter_sem == SEM_FAILED)
		return (close_semaphores(data), ft_error(ERR_SEM_CREATE));
	while (++i < data->number_of_philos)
	{
		philos[i].meal_sem = sem_open("meal_sem", O_CREAT, 0644, 1);
		if (philos[i].meal_sem == SEM_FAILED)
			return (close_semaphores(data), ft_error(ERR_SEM_CREATE));
	}
	return (SUCCESS);
}

void	close_semaphores(t_data *data)
{
	sem_close(data->sim_state_sem);
	sem_close(data->print_sem);
	sem_close(data->forks_counter_sem);
	unlink_semaphores();
}
