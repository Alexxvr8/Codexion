/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 11:28:08 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/03 04:07:04 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
 * Prints an error message on stderr as "ERROR: <msg>".
 *
 * Always returns -1 so callers can write return (print_error("..."));.
 *
 * Args:
 *     msg: Description of the error, without trailing newline.
 *
 * Returns:
 *     -1, always.
 */
int	print_error(const char *msg)
{
	fprintf(stderr, "ERROR: %s\n", msg);
	return (-1);
}

/*
 * Prints "<ms> <id> <msg>" for a coder, unless the simulation has stopped.
 *
 * The timestamp is taken while holding log_mtx so lines always come out in
 * time order. The stop flag is checked under the same mutex, which is what
 * guarantees that nothing is printed after a burnout line. Lock order is
 * always log_mtx, then stop_mtx (taken inside sim_stopped()).
 *
 * Args:
 *     coder: Coder whose state changed.
 *     msg: State text, exactly as the subject spells it.
 */
void	log_state(t_coder *coder, const char *msg)
{
	pthread_mutex_lock(&coder->sim->log_mtx);
	if (!sim_stopped(coder->sim))
		printf("%ld %d %s\n", elapsed_ms(coder->sim), coder->id, msg);
	pthread_mutex_unlock(&coder->sim->log_mtx);
}

/*
 * Announces a burnout and stops the simulation atomically.
 *
 * Holding log_mtx and stop_mtx together means no other line can be printed
 * between the burnout and the stop. Only the first call prints: if the
 * simulation had already stopped, nothing is written. stop is read
 * directly because stop_mtx is already held by this thread. Waking the
 * threads that sleep on dongle conditions is left to the monitor.
 *
 * Args:
 *     sim: Simulation to stop.
 *     id: Number of the coder that burned out.
 */
void	log_burnout(t_sim *sim, int id)
{
	pthread_mutex_lock(&sim->log_mtx);
	pthread_mutex_lock(&sim->stop_mtx);
	if (sim->stop == 0)
	{
		sim->stop = 1;
		printf("%ld %d burned out\n", elapsed_ms(sim), id);
	}
	pthread_mutex_unlock(&sim->stop_mtx);
	pthread_mutex_unlock(&sim->log_mtx);
}
