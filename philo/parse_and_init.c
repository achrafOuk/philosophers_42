/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_and_init.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 15:47:54 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 15:49:20 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static t_bool	is_valid_input(char *input, int *paramter, int min_value)
{
	*paramter = ft_atoi(input);
	if (*paramter <= min_value)
	{
		ft_error(input);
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
	
	if (is_valid_input(argv[1], &data->number_of_philos, 0) == FALSE)
		return (ERROR);
	if (data->number_of_philos < 0)
		return (ERROR);
	if (is_valid_input(argv[2], &data->time_to_die, 0) == FALSE)
		return (ERROR);
	if (is_valid_input(argv[3], &data->time_to_eat, 0) == FALSE)
		return (ERROR);
	if (is_valid_input(argv[4], &data->time_to_sleep, 0) == FALSE)
		return (ERROR);
	data->number_of_meals_to_eat = -1;
	if (argc == 6)
	{
		if (is_valid_input(argv[5], &data->number_of_meals_to_eat, 0) == FALSE)
			return (ERROR);
	}
	data->is_sim_end = 0;
	pthread_mutex_init(&data->sim_state_lock, NULL);
	pthread_mutex_init(&data->print_lock, NULL);
	return (0);
}
