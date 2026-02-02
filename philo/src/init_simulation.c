/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_simulation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcacere <alcacere@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 21:48:14 by alcacere          #+#    #+#             */
/*   Updated: 2026/02/02 02:57:43 by alcacere         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_forks(t_simulation_state *state)
{
	int	i;

	state->forks = malloc(sizeof(pthread_mutex_t *) * state->n_philos);
	if (!state->forks)
		return (1);
	i = 0;
	while (i < state->n_philos)
	{
		state->forks[i] = malloc(sizeof(pthread_mutex_t));
		if (!state->forks[i])
			return (1);
		if (pthread_mutex_init(state->forks[i], NULL) != 0)
			return (1);
		i++;
	}
	return (0);
}

static int	init_philos(t_simulation_state *state)
{
	int	i;

	state->philos = malloc(sizeof(t_philo) * state->n_philos);
	if (!state->philos)
		return (1);
	i = 0;
	while (i < state->n_philos)
	{
		state->philos[i].id = i + 1;
		state->philos[i].eaten_meals = 0;
		state->philos[i].last_meal = state->start_time;
		state->philos[i].state = state;
		if (pthread_mutex_init(&state->philos[i].meal_lock, NULL) != 0)
			return (1);
		state->philos[i].left_fork = state->forks[i];
		state->philos[i].right_fork = state->forks[(i + 1) % state->n_philos];
		i++;
	}
	return (0);
}

static int	init_global_mutexes(t_simulation_state *state)
{
	state->write_lock = malloc(sizeof(pthread_mutex_t));
	if (!state->write_lock)
		return (1);
	if (pthread_mutex_init(state->write_lock, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&state->sim_lock, NULL) != 0)
		return (1);
	return (0);
}

int	init_simulation(t_simulation_state *state, int ac, char **av)
{
	state->philos = NULL;
	state->forks = NULL;
	state->write_lock = NULL;
	state->n_philos = (int)ft_atol(av[1]);
	state->time_to[TIME_TO_DIE] = ft_atol(av[2]);
	state->time_to[TIME_TO_EAT] = ft_atol(av[3]);
	state->time_to[TIME_TO_SLEEP] = ft_atol(av[4]);
	if (ac == 6)
		state->max_meals = (int)ft_atol(av[5]);
	else
		state->max_meals = -1;
	if (validate_args(state))
		return (1);
	state->simulation_running = 1;
	state->start_time = get_time();
	if (init_global_mutexes(state))
		return (error_exit(MALLOC_ERROR, state));
	if (init_forks(state))
		return (error_exit(MALLOC_ERROR, state));
	if (init_philos(state))
		return (error_exit(MALLOC_ERROR, state));
	return (0);
}
