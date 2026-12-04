/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 03:23:49 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/04 02:41:23 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
 * Reads the stop flag under its mutex.
 *
 * The value is copied before unlocking so the function never returns
 * while still holding stop_mtx.
 *
 * Args:
 *     sim: Simulation whose stop flag is read.
 *
 * Returns:
 *     1 if the simulation must end, 0 otherwise.
 */
int	sim_stopped(t_sim *sim)
{
	int	stop;

	pthread_mutex_lock(&sim->stop_mtx);
	stop = sim->stop;
	pthread_mutex_unlock(&sim->stop_mtx);
	return (stop);
}

/*
 * Raises the stop flag and wakes every thread waiting on a dongle.
 *
 * A thread asleep in pthread_cond_wait() never checks the flag by itself,
 * so every dongle condition is broadcast. Each broadcast is done while
 * holding the dongle mutex to avoid a lost wakeup between a waiter's check
 * and its wait. stop_mtx is released first so no two locks are held at once.
 * Calling it twice is harmless.
 *
 * Args:
 *     sim: Simulation to stop.
 */
void	set_stop(t_sim *sim)
{
	int	i;

	pthread_mutex_lock(&sim->stop_mtx);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->stop_mtx);
	i = 0;
	while (i < sim->p.n_coders)
	{
		pthread_mutex_lock(&sim->dongles[i].mtx);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].mtx);
		i++;
	}
}
