/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 11:14:50 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/05 04:07:15 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <sys/time.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <limits.h>

/* Each dongle can only be requested by its two neighbours. */
# define QUEUE_CAP 2

/* Sleep step in us: precise timing, yet light on CPU with many threads. */
# define SLEEP_STEP_US 500

/* Monitor poll period in us: far below the 10 ms burnout log tolerance. */
# define MONITOR_STEP_US 1000

/*
 * Arbitration policy used by the dongles.
 *
 * Attributes:
 *     FIFO: Grant the dongle to the earliest request.
 *     EDF: Grant it to the coder closest to burning out.
 */
typedef enum e_sched
{
	FIFO,
	EDF
}	t_sched;

/*
 * Simulation parameters, read-only once parsed (no mutex needed).
 *
 * Attributes:
 *     n_coders: Number of coders, and of dongles.
 *     n_compiles: Compiles each coder needs before the simulation ends.
 *     t_burnout: Max ms between two compile starts before burning out.
 *     t_compile: Duration of a compile in ms.
 *     t_debug: Duration of debugging in ms.
 *     t_refactor: Duration of refactoring in ms.
 *     cooldown: Ms a released dongle stays unavailable.
 *     sched: Arbitration policy, FIFO or EDF.
 */
typedef struct s_params
{
	int					n_coders;
	int					n_compiles;
	long				t_burnout;
	long				t_compile;
	long				t_debug;
	long				t_refactor;
	long				cooldown;
	t_sched				sched;
}	t_params;

/*
 * One request waiting in a dongle queue.
 *
 * Attributes:
 *     key: Priority, lower first (arrival turn in FIFO, deadline in EDF).
 *     seq: Arrival order, used to break ties between equal keys.
 *     id: Coder that made the request.
 */
typedef struct s_entry
{
	long				key;
	long				seq;
	int					id;
}	t_entry;

/*
 * Fixed-capacity binary min-heap of requests, ordered by key then seq.
 *
 * Attributes:
 *     data: Array of cap entries.
 *     size: Number of entries currently stored.
 *     cap: Maximum number of entries.
 */
typedef struct s_heap
{
	t_entry				*data;
	int					size;
	int					cap;
}	t_heap;

/*
 * Shared resource placed between two coders.
 *
 * Attributes:
 *     mtx: Protects every other field of the dongle.
 *     cond: Lets waiting coders sleep until the dongle may be free.
 *     in_use: 1 while a coder holds the dongle, 0 otherwise.
 *     available_at: Ms since start when the cooldown ends.
 *     queue: Pending requests, served according to the scheduler.
 */
typedef struct s_dongle
{
	pthread_mutex_t		mtx;
	pthread_cond_t		cond;
	int					in_use;
	long				available_at;
	t_heap				queue;
}	t_dongle;

typedef struct s_sim	t_sim;

/*
 * One coder, run by its own thread.
 *
 * Attributes:
 *     id: Coder number, from 1 to n_coders.
 *     thread: Thread running the coder routine.
 *     left: Dongle on its left, borrowed from the simulation.
 *     right: Dongle on its right; same as left when there is one coder.
 *     last_compile: Ms since start of the last compile start.
 *     compiles: Number of compiles done so far.
 *     data_mtx: Protects last_compile and compiles (read by the monitor).
 *     sim: Back pointer to the simulation, instead of globals.
 */
typedef struct s_coder
{
	int					id;
	pthread_t			thread;
	t_dongle			*left;
	t_dongle			*right;
	long				last_compile;
	int					compiles;
	pthread_mutex_t		data_mtx;
	t_sim				*sim;
}	t_coder;

/*
 * Whole simulation state, owned by main and shared through pointers.
 *
 * Attributes:
 *     p: Parsed parameters.
 *     start: Absolute start time in ms, set right before the threads.
 *     stop: 1 once the simulation must end, protected by stop_mtx.
 *     stop_mtx: Protects stop.
 *     log_mtx: Serializes every line written to stdout.
 *     seq: Global arrival counter for FIFO keys, protected by seq_mtx.
 *     seq_mtx: Protects seq.
 *     coders: Array of n_coders coders, owned here.
 *     dongles: Array of n_coders dongles, owned here.
 *     monitor: Thread that detects burnouts and the end condition.
 */
struct s_sim
{
	t_params			p;
	long				start;
	int					stop;
	pthread_mutex_t		stop_mtx;
	pthread_mutex_t		log_mtx;
	long				seq;
	pthread_mutex_t		seq_mtx;
	t_coder				*coders;
	t_dongle			*dongles;
	pthread_t			monitor;
};

/* parse.c */
int		parse_args(int argc, char **argv, t_params *p);

/* init.c */
int		init_sim(t_sim *sim, t_params *p);

/* log.c */
int		print_error(const char *msg);
void	log_state(t_coder *coder, const char *msg);
void	log_burnout(t_sim *sim, int id);

/* heap.c */
int		heap_init(t_heap *heap, int cap);
void	heap_free(t_heap *heap);
int		heap_push(t_heap *heap, t_entry entry);
int		heap_pop(t_heap *heap, t_entry *out);
int		heap_remove(t_heap *heap, int id);

/* heap_utils.c */
int		entry_before(t_entry a, t_entry b);
void	entry_swap(t_entry *a, t_entry *b);
void	sift_up(t_heap *heap, int i);
void	sift_down(t_heap *heap, int i);
t_entry	*heap_peek(t_heap *heap);

/* cleanup.c */
void	destroy_dongles(t_sim *sim, int n);
void	destroy_coders(t_sim *sim, int n);
void	destroy_sim_mutexes(t_sim *sim);
void	cleanup_sim(t_sim *sim);

/* time.c */
long	now_ms(void);
long	elapsed_ms(t_sim *sim);
int		precise_sleep(t_sim *sim, long ms);
void	ms_to_timespec(long ms, struct timespec *ts);

/* monitor.c */
int		sim_stopped(t_sim *sim);
void	set_stop(t_sim *sim);
void	*monitor_routine(void *arg);

/* coder.c */
void	*coder_routine(void *arg);

/* threads.c */
int		start_threads(t_sim *sim);
void	join_threads(t_sim *sim);

/* dongle.c */
int		can_take(t_coder *coder, t_dongle *dongle);
void	wait_dongle(t_coder *coder, t_dongle *dongle);
int		solo_dongle(t_coder *coder, t_dongle *dongle);
void	release_dongles(t_coder *coder);

/* acquire.c */
int		take_dongles(t_coder *coder);

/* scheduler.c */
t_entry	make_request(t_coder *coder);

#endif
