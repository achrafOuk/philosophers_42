/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_current_time.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 13:19:38 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 13:20:47 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

long long	get_current_time(struct timeval start)
{
	struct timeval	current;
	long long		result;

	gettimeofday(&current, NULL);
	result = (current.tv_sec - start.tv_sec) * 1000;
	result += (current.tv_usec - start.tv_usec) / 1000;
	return (result);
}
