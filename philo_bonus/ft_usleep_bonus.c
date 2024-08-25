/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_usleep_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 16:27:03 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/25 11:15:59 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

void	ft_usleep(long usec)
{
	struct timeval	start;

	gettimeofday(&start, NULL);
	while (get_current_time(start) < usec)
		usleep(500);
}
