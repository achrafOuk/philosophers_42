/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   forks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 13:13:25 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/22 16:16:15 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"


void put_forks(t_philosopher *philo, int put_right, int put_left)
{
    if (put_right)
        pthread_mutex_unlock(philo->right_fork_lock);

    if (put_left)
        pthread_mutex_unlock(philo->left_fork_lock);
}

int    take_fork(t_philosopher *philo, t_data *data)
{
    if (get_sim_state(data))
        return (1);
    pthread_mutex_lock(philo->right_fork_lock);
    if (get_sim_state(data))
        return (put_forks(philo, 1, 0) , 1);
    print_action(philo, TAKE_FORK);
    if (data->number_of_philos == 1)
        return (put_forks(philo, 1, 0), 1);
    pthread_mutex_lock(philo->left_fork_lock);
    if (get_sim_state(data))
    {
        return (put_forks(philo, 1, 1), 1);
    }
    print_action(philo, TAKE_FORK);
    return (0);
}
