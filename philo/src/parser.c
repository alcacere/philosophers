#include "philo.h"

static void	init_simulation(t_simulation_state state, int ac, char **av)
{
	state.n_philos = ft_atol(av[1]);
	state.time_to[TIME_TO_DIE] = ft_atol(av[2]);
	state.time_to[TIME_TO_EAT] = ft_atol(av[3]);
	state.time_to[TIME_TO_SLEEP] = ft_atol(av[4]);
	if (ac == 6)
		state.max_meals = ft_atol(av[5]);
	else
		state.max_meals = -1;
}

static void	validate_args(t_simulation_state state)
{
	if (state.n_philos < 1 || state.n_philos > 200)
		error_handler(MAX_PHILO_ERROR);
	if (state.time_to[TIME_TO_DIE] < 1 || state.time_to[TIME_TO_EAT] < 1
		|| state.time_to[TIME_TO_SLEEP] < 1)
		error_handler(TIMETO_ARG_ERROR);
	if (state.max_meals < -1)
		error_handler(MAX_MEAL_ARG_ERROR);
}

void	parse_input(int ac, char **av, t_simulation_state state)
{
	if (ac < 5 || ac > 6)
		error_handler(NUM_ARG_ERROR);
	init_simulation(state, ac, av);
	validate_args(state);
}
