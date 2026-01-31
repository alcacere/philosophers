/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcacere <alcacere@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 21:47:30 by alcacere          #+#    #+#             */
/*   Updated: 2026/02/01 00:29:58 by alcacere         ###   ########.fr       */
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

static void	update_meal_status(t_philo *philo)
{
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal = get_time();
	philo->eaten_meals++;
	pthread_mutex_unlock(&philo->meal_lock);
}

static void	lock_forks(t_philo *philo, pthread_mutex_t **first,
						pthread_mutex_t **second)
{
	if (philo->id % 2 == 0)
	{
		*first = philo->right_fork;
		*second = philo->left_fork;
	}
	else
	{
		*first = philo->left_fork;
		*second = philo->right_fork;
	}
	pthread_mutex_lock(*first);
	print_message(philo, "has taken a fork");
	if (philo->state->n_philos != 1)
	{
		pthread_mutex_lock(*second);
		print_message(philo, "has taken a fork");
	}
}

static void	eat_routine(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	lock_forks(philo, &first, &second);
	if (philo->state->n_philos == 1)
	{
		ft_usleep(philo->state->time_to[TIME_TO_DIE]);
		pthread_mutex_unlock(first);
		return ;
	}
	print_message(philo, "is eating");
	update_meal_status(philo);
	ft_usleep(philo->state->time_to[TIME_TO_EAT]);
	pthread_mutex_unlock(second);
	pthread_mutex_unlock(first);
}

static int	is_simulation_active(t_philo *philo)
{
	int	active;

	pthread_mutex_lock(&philo->state->sim_lock);
	active = philo->state->simulation_running;
	pthread_mutex_unlock(&philo->state->sim_lock);
	return (active);
}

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
		if (philo->state->n_philos % 2 != 0)
			ft_usleep(10);
	}
	return (NULL);
}

