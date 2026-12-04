/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 02:06:38 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/04 04:25:24 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Waits for the first n coder threads to finish. */
static void	join_coders(t_sim *sim, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
}

/* Launches every coder thread; on failure stops and joins them. 0 or -1. */
static int	start_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->p.n_coders)
	{
		if (pthread_create(
				&sim->coders[i].thread,
				NULL,
				coder_routine,
				&sim->coders[i]
			) != 0)
			break ;
		i++;
	}
	if (i == sim->p.n_coders)
		return (0);
	set_stop(sim);
	join_coders(sim, i);
	return (print_error("failed to create the coder threads"));
}

/*
 * Sets the simulation start time and launches the coders and the monitor.
 *
 * If any creation fails, the threads already running are stopped and
 * joined before returning, so the caller can safely clean up.
 *
 * Args:
 *     sim: Fully initialized simulation.
 *
 * Returns:
 *     0 if every thread started, -1 otherwise (error already printed).
 */
int	start_threads(t_sim *sim)
{
	sim->start = now_ms();
	if (start_coders(sim))
		return (-1);
	if (pthread_create(&sim->monitor, NULL, monitor_routine, sim) != 0)
	{
		set_stop(sim);
		join_coders(sim, sim->p.n_coders);
		return (print_error("failed to create the monitor thread"));
	}
	return (0);
}

/*
 * Waits for every coder thread, then for the monitor.
 *
 * Args:
 *     sim: Simulation whose threads were all started.
 */
void	join_threads(t_sim *sim)
{
	join_coders(sim, sim->p.n_coders);
	pthread_join(sim->monitor, NULL);
}
