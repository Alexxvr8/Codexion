/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 11:52:52 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/03 02:02:57 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
 * Destroys the first n dongles and frees the dongle array.
 *
 * Each dongle is torn down in reverse creation order (queue, condition
 * variable, mutex). Only the first n are touched because the remaining
 * slots were never initialized. The array is freed even when n is 0 and
 * the pointer is reset to NULL so a second call is harmless.
 *
 * Args:
 *     sim: Simulation that owns the dongle array.
 *     n: Number of fully initialized dongles, from 0 to n_coders.
 */
void	destroy_dongles(t_sim *sim, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		heap_free(&sim->dongles[i].queue);
		pthread_cond_destroy(&sim->dongles[i].cond);
		pthread_mutex_destroy(&sim->dongles[i].mtx);
		i++;
	}
	free(sim->dongles);
	sim->dongles = NULL;
}

/*
 * Destroys the mutex of the first n coders and frees the coder array.
 *
 * The left and right dongles are not released here: they belong to the
 * simulation and are only borrowed by each coder.
 *
 * Args:
 *     sim: Simulation that owns the coder array.
 *     n: Number of fully initialized coders, from 0 to n_coders.
 */
void	destroy_coders(t_sim *sim, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_mutex_destroy(&sim->coders[i].data_mtx);
		i++;
	}
	free(sim->coders);
	sim->coders = NULL;
}

/*
 * Destroys the simulation-wide mutexes in reverse creation order.
 *
 * Args:
 *     sim: Simulation whose stop, log and seq mutexes were all created.
 */
void	destroy_sim_mutexes(t_sim *sim)
{
	pthread_mutex_destroy(&sim->seq_mtx);
	pthread_mutex_destroy(&sim->log_mtx);
	pthread_mutex_destroy(&sim->stop_mtx);
}

/*
 * Releases every resource of a fully initialized simulation.
 *
 * Teardown mirrors init_sim() in reverse: coders first (they point to the
 * dongles), then dongles, then the simulation mutexes. Must only be called
 * after init_sim() succeeded and, once threads exist, after every join,
 * since destroying a locked mutex or a waited-on condition is undefined.
 *
 * Args:
 *     sim: Simulation to tear down. The struct itself is not freed.
 */
void	cleanup_sim(t_sim *sim)
{
	destroy_coders(sim, sim->p.n_coders);
	destroy_dongles(sim, sim->p.n_coders);
	destroy_sim_mutexes(sim);
}
