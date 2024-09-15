/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_usleep.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 13:18:44 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 13:19:24 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	ft_usleep(t_data	*data, long usec)
{
	struct timeval	start;

	gettimeofday(&start, NULL);
	while (get_current_time(start) < usec)
	{
		if (get_sim_state(data))
			break ;
		usleep(100);
	}
}
