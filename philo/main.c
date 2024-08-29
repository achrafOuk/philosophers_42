/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/30 19:09:27 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/30 19:22:26 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	main(int argc, char **argv)
{
	t_data			data;
	t_philosopher	*philos;

	philos = NULL;
	if (parser_and_init(argc, argv, &data))
		return (free_program_mutex(&data), TRUE);
	if (gettimeofday(&data.start, NULL) == -1)
		return (ft_error(NO_TIME_ACCESS_ERR), free_program_mutex(&data), TRUE);
	philos = malloc(sizeof(t_philosopher) * data.number_of_philos);
	if (!philos)
		return (free_program_mutex(&data), EXIT_FAILURE);
	if (!create_philosophers(philos, &data))
		return (free_resource(&data, philos, TRUE));
	free_resource(&data, philos, FALSE);
	return (EXIT_SUCCESS);
}
