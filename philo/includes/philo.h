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
	int					id;					// ID del filósofo (1 a n_philos)
	int					eaten_meals;		// Contador de comidas
	long				last_meal;			// Última vez que comió (ms)
	pthread_mutex_t		meal_lock;			// CRITICO: Protege last_meal y eaten_meals
	pthread_mutex_t		*left_fork;
	pthread_mutex_t		*right_fork;
	t_simulation_state	*state;				// Puntero al estado general (antes table_state)
} t_philo;

typedef struct s_simulation_state
	pthread_mutex_t		**forks;			// Array de mutex para los tenedores
	int					simulation_running;	// Bandera para detener la simulación
	pthread_mutex_t		sim_lock;			// Protege la bandera simulation_running (antes dead_lock)
	pthread_mutex_t		*write_lock;		// Para evitar mensajes entremezclados en printf
	t_philo				*philos;			// Array de estructuras de filósofos
	long				start_time;
	long				time_to[3];			// die, eat, sleep
	int					n_philos;
	int					max_meals;
} t_simulation_state;

// Parsing functions;
void	error_handler(t_error error);
void	parse_input(int ac, char **av, t_simulation_state *state);
long	ft_atol(const char *str);

// Inits;
void	init_simulation(t_simulation_state *state, int ac, char **av);

// Time functions
long	get_time(void);
void	ft_usleep(long time_in_ms);

// routine functions;
void	*routine(void *arg);

#endif
