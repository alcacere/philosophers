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

/*
** Rutina de comer blindada contra Deadlocks.
** - Filósofos IMPARES: Toman tenedor izquierdo -> tenedor derecho.
** - Filósofos PARES: Toman tenedor derecho -> tenedor izquierdo.
** Esto rompe la circularidad del bloqueo.
*/
static void	eat_routine(t_philo *philo)
{
	pthread_mutex_t	*first_fork;
	pthread_mutex_t	*second_fork;

	if (philo->id % 2 == 0)
	{
		first_fork = philo->right_fork;
		second_fork = philo->left_fork;
	}
	else
	{
		first_fork = philo->left_fork;
		second_fork = philo->right_fork;
	}
	pthread_mutex_lock(first_fork);
	print_message(philo, "has taken a fork");
	if (philo->state->n_philos == 1)
	{
		ft_usleep(philo->state->time_to[TIME_TO_DIE]);
		pthread_mutex_unlock(first_fork);
		return ;
	}
	pthread_mutex_lock(second_fork);
	print_message(philo, "has taken a fork");
	print_message(philo, "is eating");
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal = get_time();
	philo->eaten_meals++;
	pthread_mutex_unlock(&philo->meal_lock);
	ft_usleep(philo->state->time_to[TIME_TO_EAT]);
	pthread_mutex_unlock(second_fork);
	pthread_mutex_unlock(first_fork);
}

/*
** Verifica si la simulación debe detenerse.
** Retorna 0 (false) si la simulación terminó, 1 (true) si sigue.
*/
static int	is_simulation_active(t_philo *philo)
{
	int	active;

	pthread_mutex_lock(&philo->state->sim_lock);
	active = philo->state->simulation_running;
	pthread_mutex_unlock(&philo->state->sim_lock);
	return (active);
}

/*
** Punto de entrada del hilo.
*/
void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		ft_usleep(10);
	while (is_simulation_active(philo))
	{
		eat_routine(philo);
		if (philo->state->n_philos == 1)
			break ;
		if (!is_simulation_active(philo))
			break ;
		print_message(philo, "is sleeping");
		ft_usleep(philo->state->time_to[TIME_TO_SLEEP]);
		if (!is_simulation_active(philo))
			break ;
		print_message(philo, "is thinking");
		usleep(100); 
	}
	return ;
}

