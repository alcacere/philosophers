#ifndef PHILO_H

#define PHILO_H

#include <pthread.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
#include <limits.h>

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

typedef struct s_simulation_state
{
	pthread_mutex_t **forks;
	pthread_mutex_t *dead_lock;
	pthread_mutex_t *write_lock;
	unsigned long start_time;
	unsigned long time_to[3];
	unsigned char n_philos;
	int n_meals;
	int simulation_state;
	int max_meals;
} t_simulation_state;

typedef struct s_philo
{
	pthread_t thread_id;
	int eaten_meals;
	int last_meal;
	pthread_mutex_t *left_fork;
	pthread_mutex_t *right_fork;
	pthread_mutex_t *private_mutex;
	t_simulation_state *table_state;
} t_philo;

#endif
