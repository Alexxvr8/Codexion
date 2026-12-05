/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 01:17:19 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/05 04:42:04 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Logs a dongle-free phase and sleeps it. Returns 0, or 1 if stopped. */
static int	do_phase(t_coder *coder, const char *msg, long ms)
{
	log_state(coder, msg);
	return (precise_sleep(coder->sim, ms));
}

/*
 * Runs one compile: takes both dongles, records its start, logs it,
 * sleeps, releases the dongles and counts it.
 *
 * last_compile is set once both dongles are held, since that is when the
 * compile really starts; waiting time therefore counts towards burnout.
 * The dongles are released on every path, so a coder never leaves while
 * holding one. compiles only counts finished compiles. data_mtx is never
 * held while sleeping, so the monitor can always read both fields.
 *
 * Args:
 *     coder: Coder that compiles.
 *
 * Returns:
 *     0 if the compile finished, 1 if the simulation stopped meanwhile.
 */
static int	do_compile(t_coder *coder)
{
	if (take_dongles(coder))
		return (1);
	pthread_mutex_lock(&coder->data_mtx);
	coder->last_compile = elapsed_ms(coder->sim);
	pthread_mutex_unlock(&coder->data_mtx);
	log_state(coder, "is compiling");
	if (precise_sleep(coder->sim, coder->sim->p.t_compile) == 1)
	{
		release_dongles(coder);
		return (1);
	}
	release_dongles(coder);
	pthread_mutex_lock(&coder->data_mtx);
	coder->compiles += 1;
	pthread_mutex_unlock(&coder->data_mtx);
	return (0);
}

/*
 * Thread entry point: compile, debug and refactor until the end.
 *
 * Even coders start t_compile / 2 later: all deadlines are equal at the
 * start, so letting odd coders queue first makes them compile together in
 * the first round and avoids a startup convoy. A coder never leaves on its
 * own after n_compiles; only the stop flag ends the loop.
 *
 * Args:
 *     arg: The t_coder this thread runs, passed as void *.
 *
 * Returns:
 *     NULL, always.
 */
void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->id % 2 == 0)
		precise_sleep(coder->sim, coder->sim->p.t_compile / 2);
	while (!sim_stopped(coder->sim))
	{
		if (do_compile(coder) == 1)
			break ;
		if (do_phase(coder, "is debugging", coder->sim->p.t_debug) == 1)
			break ;
		if (do_phase(coder, "is refactoring", coder->sim->p.t_refactor) == 1)
			break ;
	}
	return (NULL);
}
