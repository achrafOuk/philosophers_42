/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_resources.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 13:15:23 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 13:16:50 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	free_program_mutex(t_data *data)
{
	pthread_mutex_destroy(&data->sim_state_lock);
	pthread_mutex_destroy(&data->print_lock);
}

int	free_resource(t_data *data, t_philosopher *philos, int is_error)
{
	int	i;

	i = 0;
	while (i < data->number_of_philos)
	{
		pthread_mutex_destroy(&philos[i].fork);
		pthread_mutex_destroy(&philos[i].last_meal_lock);
		pthread_mutex_destroy(&philos[i].meal_count_lock);
		if (data->number_of_philos == 1)
			break ;
		i++;
	}
	free_program_mutex(data);
	free(philos);
	if (is_error)
		return (perror(NULL), EXIT_FAILURE);
	return (EXIT_SUCCESS);
}
