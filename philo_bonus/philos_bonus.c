/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philos_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 16:50:48 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 16:52:36 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

void	create_philosophers(t_philosopher *philos, t_data *data)
{
	int	i;

	i = -1;
	while (++i < data->number_of_philos)
	{
		memset(&philos[i], 0, sizeof(t_philosopher));
		philos[i].philo_index = i + 1;
		philos[i].data = data;
	}
}
