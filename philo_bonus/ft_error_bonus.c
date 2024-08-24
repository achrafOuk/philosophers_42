/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_error_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/05 15:39:53 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 16:21:05 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

int	ft_error(char *str)
{
	int	i;

	if (!str)
		return (1);
	i = -1;
	while (str[++i])
		write(2, &str[i], 1);
	return (1);
}
