#include "philo.h"

void    error_handler(t_error error)
{
	const char *str_error[] = {
		[NUM_ARG_ERROR]      = "Error: Wrong number of arguments",
		[FMT_ARG_ERROR]      = "Error: Wrong format of arguments",
		[MALLOC_ERROR]       = "Error: Malloc failed",
		[PTHREAD_ERROR]      = "Error: Pthread operation failed",
		[MAX_PHILO_ERROR]    = "Error: Invalid number of philosophers",
		[TIMETO_ARG_ERROR]   = "Error: Invalid time arguments",
		[MAX_MEAL_ARG_ERROR] = "Error: Invalid number of meals",
		[UNKNOWN_ERROR]      = "Error: An unknown error occurred"
    };
    if (error < 0 || error >= (sizeof(str_error) / sizeof(char *)))
        error = UNKNOWN_ERROR;
    printf("%s\n", str_error[error]);
    exit(1);
}
