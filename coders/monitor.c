/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 03:23:49 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/04 04:24:49 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Logs and stops on the first coder past t_burnout. Returns 1 if any. */
static int	check_burnout(t_sim *sim)
{
	int		i;
	long	last_compile;

	i = 0;
	while (i < sim->p.n_coders)
	{
		pthread_mutex_lock(&sim->coders[i].data_mtx);
		last_compile = sim->coders[i].last_compile;
		pthread_mutex_unlock(&sim->coders[i].data_mtx);
		if (elapsed_ms(sim) - last_compile > sim->p.t_burnout)
		{
			log_burnout(sim, sim->coders[i].id);
			set_stop(sim);
			return (1);
		}
		i++;
	}
	return (0);
}

/* Returns 1 if every coder finished n_compiles compiles, 0 otherwise. */
static int	all_compiled(t_sim *sim)
{
	int	i;
	int	compiles;

	i = 0;
	while (i < sim->p.n_coders)
	{
		pthread_mutex_lock(&sim->coders[i].data_mtx);
		compiles = sim->coders[i].compiles;
		pthread_mutex_unlock(&sim->coders[i].data_mtx);
		if (compiles < sim->p.n_compiles)
			return (0);
		i++;
	}
	return (1);
}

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

/*
 * Monitor thread: checks burnouts and the end condition about every 1 ms.
 *
 * Burnouts are checked first because they take priority over a normal end.
 * Polling every MONITOR_STEP_US keeps the burnout log well within the
 * 10 ms allowed by the subject.
 *
 * Args:
 *     arg: The t_sim to watch, passed as void *.
 *
 * Returns:
 *     NULL, always.
 */
void	*monitor_routine(void *arg)
{
	t_sim	*sim;

	sim = (t_sim *)arg;
	while (1)
	{
		if (check_burnout(sim))
			break ;
		if (all_compiled(sim))
		{
			set_stop(sim);
			break ;
		}
		usleep(MONITOR_STEP_US);
	}
	return (NULL);
}
