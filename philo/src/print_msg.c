/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_msg.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcacere <alcacere@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/01 03:17:09 by alcacere          #+#    #+#             */
/*   Updated: 2026/02/01 03:17:11 by alcacere         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_message(t_philo *philo, char *str)
{
	long	time;

	pthread_mutex_lock(philo->state->write_lock);
	pthread_mutex_lock(&philo->state->sim_lock);
	if (philo->state->simulation_running)
	{
		time = get_time() - philo->state->start_time;
		printf("%ld %d %s\n", time, philo->id, str);
	}
	pthread_mutex_unlock(&philo->state->sim_lock);
	pthread_mutex_unlock(philo->state->write_lock);
}
