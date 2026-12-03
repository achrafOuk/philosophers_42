*This project has been created as part of the 42 curriculum.*

# Philosophers

## Description

**Philosophers** is a concurrency exercise based on the dining philosophers problem. A
group of philosophers alternates between eating, sleeping, and thinking while sharing
a limited number of forks. The goal is to keep the simulation running safely, prevent
deadlocks and data races, and stop it as soon as a philosopher dies or every philosopher
has eaten the required number of times.

This repository contains two implementations:

- `philo/`: the mandatory implementation. Each philosopher is a thread and each fork
  is protected by a POSIX mutex.
- `philo_bonus/`: the bonus implementation. Each philosopher is a process and the
  shared forks are managed with POSIX semaphores.

Both programs receive the same arguments:

```text
number_of_philosophers time_to_die time_to_eat time_to_sleep
[number_of_times_each_philosopher_must_eat]
```

- `number_of_philosophers`: the number of philosophers and, in the mandatory
  implementation, the number of forks.
- `time_to_die`: maximum milliseconds between the beginning of two meals.
- `time_to_eat`: milliseconds spent eating.
- `time_to_sleep`: milliseconds spent sleeping.
- `number_of_times_each_philosopher_must_eat`: optional meal target. If every
  philosopher reaches it, the simulation ends successfully.

State changes are printed in milliseconds with the philosopher index:

```text
timestamp_in_ms X has taken a fork
timestamp_in_ms X is eating
timestamp_in_ms X is sleeping
timestamp_in_ms X is thinking
timestamp_in_ms X died
```

## Instructions

### Compilation

Compile the mandatory program:

```bash
cd philo
make
```

Compile the bonus program:

```bash
cd philo_bonus
make
```

Available Makefile rules in both directories are:

```text
make / make all    Compile the executable
make / make all    Compile the executable bonus part
make clean         Remove object files
make fclean        Remove object files and the executable
make re            Rebuild from scratch
```

### Execution

Run the mandatory implementation:

```bash
./philo/philo 5 800 200 200
```

Run it until each philosopher has eaten seven times:

```bash
./philo/philo 5 800 200 200 7
```

Run the bonus implementation:

```bash
./philo_bonus/philo_bonus 5 800 200 200
```

For a one-philosopher scenario, the philosopher can acquire only one fork and should
die at `time_to_die` milliseconds:

```bash
./philo/philo 1 800 200 200
```

Invalid or out-of-range arguments should produce an error instead of starting the
simulation.

### Testing

A typical set of manual tests is:

```bash
# No philosopher should die
./philo/philo 5 800 200 200

# All philosophers should eat exactly 7 times
./philo/philo 5 800 200 200 7

# One philosopher has access to only one fork
./philo/philo 1 800 200 200

# High contention
./philo/philo 4 310 200 100

# Bonus variant
./philo_bonus/philo_bonus 5 800 200 200 7
```

Stop a running simulation with `Ctrl+C`.

## Technical Choices

### Mandatory part

- Every philosopher has its own thread.
- Forks are represented by mutex-protected states.
- Separate mutexes protect meal timestamps and meal counters.
- A print mutex serializes output so messages do not overlap.
- A monitor checks philosopher deadlines and the optional meal target.
- Precise sleeping uses `gettimeofday()` and a small `usleep()`-based wait loop.

### Bonus part

- Every philosopher is represented by a child process.
- The table forks are represented by one semaphore containing the available fork
  count.
- Semaphores also serialize printed output and protect shared simulation and meal
  state.
- The main process creates the philosopher processes and waits for them to finish.
  It does not act as a philosopher.

## Project Structure

```text
.
|-- philo/
|   |-- Makefile
|   |-- philosophers.h
|   `-- *.c
|-- philo_bonus/
|   |-- Makefile
|   |-- philosophers_bonus.h
|   `-- *_bonus.c
`-- en.subject.pdf
```

## Resources

- 42 Philosophers subject (`en.subject.pdf`)
- POSIX Threads: `pthread_create`, `pthread_mutex_lock`, `pthread_join`
- POSIX Semaphores: `sem_open`, `sem_wait`, `sem_post`
- Linux man pages:
  - `man 3 pthread_create`
  - `man 3 pthread_mutex_lock`
  - `man 3 sem_open`
  - `man 3 gettimeofday`
- [Dining philosophers problem - Wikipedia](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [POSIX Threads Programming](https://hpc-tutorials.llnl.gov/posix/)
