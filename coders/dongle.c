/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 02:57:42 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/05 04:41:06 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
 * Tells whether a coder may take a dongle right now (mutex held).
 *
 * The coder must head the dongle queue, the dongle must be free and its
 * cooldown must be over.
 *
 * Args:
 *     coder: Coder asking.
 *     dongle: Dongle checked, with its mutex held by the caller.
 *
 * Returns:
 *     1 if it can be taken, 0 otherwise.
 */
int	can_take(t_coder *coder, t_dongle *dongle)
{
	t_entry	*first;

	first = heap_peek(&dongle->queue);
	if (first == NULL || first->id != coder->id)
		return (0);
	if (dongle->in_use == 0 && elapsed_ms(coder->sim) >= dongle->available_at)
		return (1);
	return (0);
}

/*
 * Sleeps until something may have changed on a dongle (mutex held).
 *
 * Only the cooldown ends by itself, so it is the only case using a timed
 * wait, up to the absolute instant start + available_at; gettimeofday()
 * and pthread_cond_timedwait() both use the realtime clock. In every other
 * case (in use, or not this coder's turn) a release broadcast or the stop
 * broadcast will wake the coder, so a plain wait avoids busy waiting.
 *
 * Args:
 *     coder: Coder waiting.
 *     dongle: Dongle waited on, with its mutex held by the caller.
 */
void	wait_dongle(t_coder *coder, t_dongle *dongle)
{
	struct timespec	ts;

	if (dongle->in_use || elapsed_ms(coder->sim) >= dongle->available_at)
		pthread_cond_wait(&dongle->cond, &dongle->mtx);
	else
	{
		ms_to_timespec(coder->sim->start + dongle->available_at, &ts);
		pthread_cond_timedwait(&dongle->cond, &dongle->mtx, &ts);
	}
}

/*
 * Handles a lone coder: takes the single dongle and waits for the end.
 *
 * With one coder there is only one dongle, so compiling is impossible;
 * the coder holds it until the monitor stops the simulation.
 *
 * Args:
 *     coder: The only coder.
 *     dongle: The only dongle.
 *
 * Returns:
 *     1, always: the coder never gets two dongles.
 */
int	solo_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mtx);
	dongle->in_use = 1;
	pthread_mutex_unlock(&dongle->mtx);
	log_state(coder, "has taken a dongle");
	pthread_mutex_lock(&dongle->mtx);
	while (!sim_stopped(coder->sim))
		pthread_cond_wait(&dongle->cond, &dongle->mtx);
	dongle->in_use = 0;
	pthread_mutex_unlock(&dongle->mtx);
	return (1);
}

/*
 * Frees a dongle, starts its cooldown and wakes every coder waiting for it.
 *
 * The broadcast is needed even though the dongle cannot be taken yet:
 * waiters sleeping because it was in use must wake up and switch to a
 * timed wait until the cooldown ends.
 *
 * Args:
 *     coder: Coder releasing the dongle (gives the clock and the cooldown).
 *     dongle: Dongle to release.
 */
static void	release_one(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mtx);
	dongle->in_use = 0;
	dongle->available_at = elapsed_ms(coder->sim) + coder->sim->p.cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mtx);
}

/*
 * Releases both dongles of a coder and wakes their waiters.
 *
 * Release order does not matter for deadlocks: only the take order does.
 *
 * Args:
 *     coder: Coder holding both of its dongles.
 */
void	release_dongles(t_coder *coder)
{
	release_one(coder, coder->left);
	release_one(coder, coder->right);
}
