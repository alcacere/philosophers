/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcacere <alcacere@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 21:48:37 by alcacere          #+#    #+#             */
/*   Updated: 2026/01/31 22:32:29 by alcacere         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <sys/time.h>
# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include <stdbool.h>

# define RESET   "\033[0m"
# define RED     "\033[1;31m"
# define GREEN   "\033[1;32m"
# define YELLOW  "\033[1;33m"
# define BLUE    "\033[1;34m"

typedef enum e_error
{
	NUM_ARG_ERROR,
	FMT_ARG_ERROR,
	MALLOC_ERROR,
	PTHREAD_ERROR,
	MAX_PHILO_ERROR,
	TIMETO_ARG_ERROR,
	MAX_MEAL_ARG_ERROR,
	UNKNOWN_ERROR
} t_error;

typedef enum e_time_to
{
	TIME_TO_DIE,
	TIME_TO_EAT,
	TIME_TO_SLEEP
}	t_time_to;

typedef struct s_simulation_state t_simulation_state;

typedef struct s_philo
{
	pthread_t			thread_id;
	int					id;
	int					eaten_meals;
	long				last_meal;
	pthread_mutex_t		meal_lock;
	pthread_mutex_t		*left_fork;
	pthread_mutex_t		*right_fork;
	t_simulation_state	*state;
} t_philo;

typedef struct s_simulation_state
{
	pthread_mutex_t		**forks;
	int					simulation_running;
	pthread_mutex_t		sim_lock;
	pthread_mutex_t		*write_lock;
	t_philo				*philos;
	long				start_time;
	long				time_to[3];
	int					n_philos;
	int					max_meals;
} t_simulation_state;

// Parsing functions;
void	parse_input(int ac, char **av, t_simulation_state *state);
long	ft_atol(const char *str);

// Inits;
void	init_simulation(t_simulation_state *state, int ac, char **av);

// Time functions
long	get_time(void);
void	ft_usleep(long time_in_ms);

// routine functions;
void	*routine(void *arg);
void	*monitor_routine(void *arg);

// error & cleanup
void	error_exit(t_error error, t_simulation_state *state);
void	cleanup(t_simulation_state *state);

#endif
