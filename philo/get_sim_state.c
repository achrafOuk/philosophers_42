/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_sim_state.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 13:20:54 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 13:20:55 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	get_sim_state(t_data *data)
{
	int	sim_state;

	pthread_mutex_lock(&data->sim_state_lock);
	sim_state = data->is_sim_end;
	pthread_mutex_unlock(&data->sim_state_lock);
	return (sim_state);
}
