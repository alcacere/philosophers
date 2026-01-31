#include "philo.h"

int main (int ac, char **av)
{
    t_simulation_state state;

    parse_input(ac, av, state);
    printf("%lu\n time to die", state.time_to[TIME_TO_DIE]);
    printf(state.time_to[TIME_TO_EAT]));
    printf(state.time_to[TIME_TO_SLEEP]));
    printf("Number of philosophers: %d\n", state.n_philos);
    printf("Max meals: %d\n", state.max_meals);
    return (0);
}