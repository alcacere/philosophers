/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcacere <alcacere@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 21:48:03 by alcacere          #+#    #+#             */
/*   Updated: 2026/01/31 21:48:06 by alcacere         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	join_threads(t_simulation_state *state)
{
	int	i;

	i = 0;
	while (i < state->n_philos)
	{
		if (pthread_join(state->philos[i].thread_id, NULL) != 0)
			error_exit(PTHREAD_ERROR, state);
		i++;
	}
}

static int	start_threads(t_simulation_state *state)
{
	int			i;
	pthread_t	monitor_thread;

	i = 0;
	while (i < state->n_philos)
	{
		if (pthread_create(&state->philos[i].thread_id, NULL,
				&routine, &state->philos[i]) != 0)
			error_exit(PTHREAD_ERROR, state);
		i++;
	}
	if (pthread_create(&monitor_thread, NULL, &monitor_routine, state) != 0)
		error_exit(PTHREAD_ERROR, state);
	if (pthread_join(monitor_thread, NULL) != 0)
		error_exit(PTHREAD_ERROR, state);
	join_threads(state);
	return (0);
}

int	main(int ac, char **av)
{
	t_simulation_state	state;

	if (ac < 5 || ac > 6)
		error_exit(NUM_ARG_ERROR, NULL);
	init_simulation(&state, ac, av);
	if (start_threads(&state))
		return (1);
	cleanup(&state);
	return (0);
}
