/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcacere <alcacere@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 21:48:27 by alcacere          #+#    #+#             */
/*   Updated: 2026/02/02 02:33:45 by alcacere         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	clean_philos(t_simulation_state *state)
{
	int	i;

	if (!state->philos)
		return ;
	i = 0;
	while (i < state->n_philos)
	{
		pthread_mutex_destroy(&state->philos[i].meal_lock);
		i++;
	}
	free(state->philos);
}

static void	clean_forks(t_simulation_state *state)
{
	int	i;

	if (!state->forks)
		return ;
	i = 0;
	while (i < state->n_philos)
	{
		if (state->forks[i])
		{
			pthread_mutex_destroy(state->forks[i]);
			free(state->forks[i]);
		}
		i++;
	}
	free(state->forks);
}

void	cleanup(t_simulation_state *state)
{
	if (!state)
		return ;
	clean_philos(state);
	clean_forks(state);
	if (state->write_lock)
	{
		pthread_mutex_destroy(state->write_lock);
		free(state->write_lock);
		state->write_lock = NULL;
	}
	pthread_mutex_destroy(&state->sim_lock);
}
