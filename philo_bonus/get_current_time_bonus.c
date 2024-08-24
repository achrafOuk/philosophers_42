/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_current_time_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 16:38:24 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 16:40:17 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

long long	get_current_time(struct timeval start)
{
	struct timeval	current;
	long long		result;

	gettimeofday(&current, NULL);
	result = (current.tv_sec - start.tv_sec) * 1000;
	result += (current.tv_usec - start.tv_usec) / 1000;
	return (result);
}
