/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 10:39:18 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/03 02:03:53 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Creates the stop, log and seq mutexes. Returns 0, or -1 with none left. */
static int	init_sim_mutexes(t_sim *sim)
{
	if (pthread_mutex_init(&sim->stop_mtx, NULL) != 0)
		return (print_error("failed to initialize the stop mutex"));
	if (pthread_mutex_init(&sim->log_mtx, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->stop_mtx);
		return (print_error("failed to initialize the log mutex"));
	}
	if (pthread_mutex_init(&sim->seq_mtx, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->log_mtx);
		pthread_mutex_destroy(&sim->stop_mtx);
		return (print_error("failed to initialize the seq mutex"));
	}
	return (0);
}

/* Sets up one dongle (mutex, cond, queue). Returns 0, or -1 if undone. */
static int	init_one_dongle(t_dongle *dongle)
{
	if (pthread_mutex_init(&dongle->mtx, NULL) != 0)
		return (-1);
	if (pthread_cond_init(&dongle->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&dongle->mtx);
		return (-1);
	}
	if (heap_init(&dongle->queue, QUEUE_CAP) != 0)
	{
		pthread_cond_destroy(&dongle->cond);
		pthread_mutex_destroy(&dongle->mtx);
		return (-1);
	}
	dongle->in_use = 0;
	dongle->available_at = 0;
	return (0);
}

/* Allocates and sets up every dongle. Returns 0, or -1 with none left. */
static int	init_dongles(t_sim *sim)
{
	int	i;
	int	n;

	n = sim->p.n_coders;
	sim->dongles = malloc(sizeof(*sim->dongles) * n);
	if (!sim->dongles)
		return (print_error("failed to allocate the dongles"));
	i = 0;
	while (i < n)
	{
		if (init_one_dongle(&sim->dongles[i]) != 0)
			break ;
		i++;
	}
	if (i == n)
		return (0);
	destroy_dongles(sim, i);
	return (print_error("failed to initialize the dongles"));
}

/* Allocates the coders and links their dongles. Returns 0, or -1. */
static int	init_coders(t_sim *sim)
{
	int	n;
	int	i;

	n = sim->p.n_coders;
	sim->coders = malloc(sizeof(*sim->coders) * n);
	if (!sim->coders)
		return (print_error("failed to allocate the coders"));
	i = 0;
	while (i < n)
	{
		if (pthread_mutex_init(&sim->coders[i].data_mtx, NULL) != 0)
			break ;
		sim->coders[i].id = i + 1;
		sim->coders[i].last_compile = 0;
		sim->coders[i].compiles = 0;
		sim->coders[i].sim = sim;
		sim->coders[i].left = &sim->dongles[i];
		sim->coders[i].right = &sim->dongles[(i + 1) % n];
		i++;
	}
	if (i == n)
		return (0);
	destroy_coders(sim, i);
	return (print_error("failed to initialize the coders"));
}

/*
 * Builds the whole simulation before any thread starts.
 *
 * All-or-nothing: on failure every step already done is undone in reverse
 * order, so nothing is left allocated or initialized. Times are relative
 * to the simulation start, so last_compile and available_at start at 0;
 * start itself is set right before the threads are launched.
 *
 * Args:
 *     sim: Simulation to fill. Zeroed first, then owned by the caller.
 *     p: Parsed parameters, copied into sim.
 *
 * Returns:
 *     0 on success, -1 on failure. The failing init_* helper has already
 *     printed the error, so this function prints nothing.
 */
int	init_sim(t_sim *sim, t_params *p)
{
	memset(sim, 0, sizeof(*sim));
	sim->p = *p;
	if (init_sim_mutexes(sim) != 0)
		return (-1);
	if (init_dongles(sim) != 0)
	{
		destroy_sim_mutexes(sim);
		return (-1);
	}
	if (init_coders(sim) != 0)
	{
		destroy_dongles(sim, sim->p.n_coders);
		destroy_sim_mutexes(sim);
		return (-1);
	}
	return (0);
}
