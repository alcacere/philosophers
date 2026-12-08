*This project has been created as part of the 42 curriculum by alcacere.*

<div align="center">

# philosophers

**The dining philosophers problem: threads, mutexes and avoiding deadlocks and data races.**

![42 Madrid](https://img.shields.io/badge/42-Madrid-000000?style=flat-square&logo=42&logoColor=white)
![Language](https://img.shields.io/badge/C-00599C?style=flat-square&logo=c&logoColor=white)
![Threads](https://img.shields.io/badge/pthreads-mutex-informational?style=flat-square)
![Norminette](https://img.shields.io/badge/norminette-passing-2ea44f?style=flat-square)

</div>

---

## Description

N philosophers sit at a round table with one fork between each pair of neighbours. A philosopher needs **both** forks to eat, then sleeps, then thinks, and repeats. If one goes `time_to_die` ms without eating, they die and the simulation stops.

Every philosopher is a **thread** and every fork is a **mutex**. The goal is a simulation with no deadlocks, no data races, and a death reported within 10 ms of when it happens.

### How it works

- **Deadlock prevention.** Even-numbered philosophers pick up the right fork first and odd-numbered ones the left fork first, so a circular wait cannot form.
- **Staggered start.** Even philosophers wait 10 ms before starting, and with an odd number of philosophers thinkers yield briefly, so the forks are shared fairly.
- **Monitor thread.** A separate thread checks every philosopher's `last_meal` once per millisecond and detects deaths, or ends the run once everyone has eaten `must_eat` times.
- **Mutex-protected state.** `last_meal` and `eaten_meals` have a per-philosopher `meal_lock`, the running flag has a `sim_lock`, and a `write_lock` keeps log lines from mixing and stops any output after a death.
- **Precise sleeping.** `ft_usleep` sleeps in small steps and checks the clock, because a single `usleep()` call can overshoot.
- **Edge cases:** a single philosopher takes one fork and dies on time. Input is validated: 1–200 philosophers, times of at least 60 ms, and no overflow.

## Instructions

```bash
git clone https://github.com/alcacere/philosophers.git
cd philosophers/philo
make
```

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [must_eat]
```

```bash
./philo 5 800 200 200       # nobody should die
./philo 5 800 200 200 7     # stops once everyone has eaten 7 times
./philo 4 310 200 100       # a philosopher dies
./philo 1 800 200 200       # one fork only: dies at 800 ms
```

Output format (`timestamp_ms id action`):

```text
0 1 has taken a fork
0 1 has taken a fork
0 1 is eating
200 1 is sleeping
400 1 is thinking
```

## Project structure

```text
philosophers/philo/
├── Makefile
├── includes/philo.h
└── src/
    ├── main.c  parser.c  validation_utils.c  init_simulation.c
    ├── routine.c        # philosopher life cycle
    ├── monitor.c        # death and meal checks
    ├── time.c           # get_time, ft_usleep
    └── print_msg.c  error_handler.c  cleanup.c
```

## Resources

- [Dining philosophers problem — Wikipedia](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- `man 3 pthread_create`, `man 3 pthread_mutex_lock`
- Testing data races: `cc -fsanitize=thread` or `valgrind --tool=helgrind`

**Use of AI:** this README was drafted with AI assistance from the repository's code and reviewed by the author. All code was written by the author.
