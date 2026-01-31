/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcacere <alcacere@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 21:48:21 by alcacere          #+#    #+#             */
/*   Updated: 2026/01/31 21:49:14 by alcacere         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	error_exit(t_error error, t_simulation_state *state)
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
	printf("%s%s%s\n", RED, str_error[error], RESET);
	if (state)
		cleanup(state);
	exit(1);
}

