/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcacere <alcacere@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 21:47:21 by alcacere          #+#    #+#             */
/*   Updated: 2026/01/31 22:10:42 by alcacere         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "philo.h"

long	get_time(void)
{
	struct timeval	time_value;

	if (gettimeofday(&time_value, NULL))
		return (error_exit(UNKNOWN_ERROR, NULL), 0);
	return ((time_value.tv_sec * 1000) + (time_value.tv_usec / 1000));
}

void	ft_usleep(long time_in_ms)
{
	long	start_time;

	start_time = get_time();
	while (get_time() - start_time < time_in_ms)
		usleep(500);
}
