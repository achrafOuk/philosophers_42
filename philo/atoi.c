/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   atoi.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/31 19:09:28 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 16:15:57 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static int	ft_isspace(char c)
{
	return (('\t' <= c && c <= '\r') || c == ' ');
}

static int	ft_isdigit(char c)
{
	return ('0' <= c && c <= '9');
}

static int	get_result(unsigned long long result)
{
	if (result > INT_MAX)
		return (-1);
	return (result);
}

int	ft_atoi(const char *str)
{
	int						i;
	unsigned long long int	result;

	i = 0;
	result = 0;
	while (ft_isspace(str[i]))
		i++;
	if (str[i] == '-')
		return (-1);
	else if (str[i] == '+')
		i++;
	while (str[i] != '\0' && ft_isdigit(str[i]))
		result = (10 * result) + (str[i++] - 48);
	if (str[i] != '\0')
		return (-1);
	return (get_result(result));
}
