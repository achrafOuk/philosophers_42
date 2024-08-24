/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 16:19:51 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 16:20:26 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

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
