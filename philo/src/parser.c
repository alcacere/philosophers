/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcacere <alcacere@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 21:47:43 by alcacere          #+#    #+#             */
/*   Updated: 2026/02/02 02:31:30 by alcacere         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	validate_args(t_simulation_state *state)
{
	if (state->n_philos < 1 || state->n_philos > 200)
		return (error_exit(MAX_PHILO_ERROR, state));
	if (state->time_to[TIME_TO_DIE] < 1 || state->time_to[TIME_TO_EAT] < 1
		|| state->time_to[TIME_TO_SLEEP] < 1)
		return (error_exit(TIMETO_ARG_ERROR, state));
	if (state->time_to[TIME_TO_DIE] < 60 || state->time_to[TIME_TO_EAT] < 60
		|| state->time_to[TIME_TO_SLEEP] < 60)
		return (error_exit(TIMETO_ARG_ERROR, state));
	if (state->max_meals < -1)
		return (error_exit(MAX_MEAL_ARG_ERROR, state));
	return (0);
}

int	parse_input(int ac, char **av, t_simulation_state *state)
{
	if (ac < 5 || ac > 6)
		return (error_exit(NUM_ARG_ERROR, NULL));
	if (init_simulation(state, ac, av))
		return (1);
	if (validate_args(state))
		return (1);
	return (0);
}
