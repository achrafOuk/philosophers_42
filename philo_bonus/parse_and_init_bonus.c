/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_and_init_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/04 17:35:46 by aoukouho          #+#    #+#             */
/*   Updated: 2024/09/04 17:35:47 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

t_bool	is_valid_input(char *input, char *key, int *paramter, int min_value)
{
	*paramter = ft_atoi(input);
	if (*paramter <= min_value)
	{
		ft_error(key);
		ft_error(" is not a valid argument \n");
		return (FALSE);
	}
	return (TRUE);
}

int	parser_and_init(int argc, char **argv, t_data *data)
{
	if (argc != 5 && argc != 6)
	{
		ft_error(USAGE);
		return (ERROR);
	}
	if (!is_valid_input(argv[1], PHILOS_NUMBER, &data->number_of_philos, 0))
		return (ERROR);
	if (data->number_of_philos < 0)
		return (ERROR);
	if (data->number_of_philos >= 2000)
		return (ft_error(PHILO_LIMIT), ERROR);
	if (!is_valid_input(argv[2], DIE_TIME, &data->time_to_die, 0))
		return (ERROR);
	if (!is_valid_input(argv[3], EAT_TIME, &data->time_to_eat, 0))
		return (ERROR);
	if (!is_valid_input(argv[4], SLEEP_TIME, &data->time_to_sleep, 0))
		return (ERROR);
	data->number_of_meals_to_eat = -1;
	if (argc == 6)
	{
		return (!is_valid_input(argv[5], MEALS_COUNT,
				&data->number_of_meals_to_eat, 0));
	}
	return (SUCCESS);
}
