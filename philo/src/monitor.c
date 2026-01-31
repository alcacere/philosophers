#include "philo.h"

// Checks if a philo has died, return 1 if he died or 0 if he does not;
static int	philo_died(t_philo *philo)
{
	long	elapsed;
	long	time_to_die;

	if (!pthread_mutex_lock(&philo->meal_lock) != 0)
		return (0);
	elapsed = get_time() - philo->last_meal;
	time_to_die = philo->state->time_to[TIME_TO_DIE];
	pthread_mutex_unlock(&philo->meal_lock);
	if (elapsed > time_to_die)
		return (1);
	return (0);
}

// Checks if every philo has eat the specified number of meals
// return 0 if it has not, or 1 if it has;
static int	check_all_eat(t_simulation_state *state)
{
	int	i;
	int	finished_eating;

	if (state->max_meals == -1)
		return (0);
	finished_eating = 0;
	i = 0;
	while (i < state->n_philos)
	{
		pthread_mutex_lock(state->philos[i].meal_lock);
		if (state->philos[i].eaten_meals >= state->max_meals)
			finished_eating++;
		pthread_mutex_unlock(&state->philos[i].meal_lock);
		i++;
	}
	if (finished_eating == state->n_philos)
	{
		pthread_mutex_lock(&state->sim_lock);
		state->simulation_running = 0;
		pthread_mutex_unlock(&state->sim_lock);
		return (1);
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_simulation_state	*state;
	int					i;

	state = (t_simulation_state *)arg;
	while (true)
	{
		i = 0;
		while (i < state->n_philos)
		{
			if (philo_died(&state->philos[i]))
			{
				pthread_mutex_lock(&state->write_lock);
				printf("%ld %d died\n", get_time() - state->start_time,
					state->philos[i].id);
				pthread_mutex_unlock(&state->write_lock);
				pthread_mutex_lock(&state->sim_lock);
				state->simulation_running = 0;
				pthread_mutex_unlock(&state->sim_lock);
				return (NULL);
			}
			i++;
		}
		if (check_all_eat(state))
			return (NULL);
		usleep(1000);
	}
	return (NULL);
}
