/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/05 15:26:55 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/25 11:28:38 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers_bonus.h"

int	main(int argc, char **argv)
{
	t_philosopher	*philos;
	t_data			data;

	if (parser_and_init(argc, argv, &data))
		return (EXIT_FAILURE);
	if (gettimeofday(&data.start, NULL) == -1)
		return (ft_error("Cannot get the current time\n"));
	philos = malloc(sizeof(t_philosopher) * data.number_of_philos);
	if (!philos)
		return (ft_error(ERR_MALLOC));
	create_philosophers(philos, &data);
	if (init_semaphores(&data, philos))
		return (free(philos), EXIT_FAILURE);
	if (!start_simulation(philos))
		return (free(philos), close_semaphores(&data), EXIT_FAILURE);
	return (free(philos), close_semaphores(&data), EXIT_SUCCESS);
}
