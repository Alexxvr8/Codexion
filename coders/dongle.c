/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 02:57:42 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/05 03:20:04 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Returns 1 if the dongle is free and out of cooldown (mutex held), else 0. */
static int	can_take(t_coder *coder, t_dongle *dongle)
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
 * Waits until a dongle can be taken, then takes it.
 *
 * While the dongle is in use, the holder's release broadcast is the wake-up,
 * so a plain wait is enough. While it is free but cooling down, nobody will
 * signal the end of the cooldown, so a timed wait sleeps until that absolute
 * instant (start + available_at). gettimeofday() and the default clock of
 * pthread_cond_timedwait() are both the realtime clock, so the two agree.
 * The stop flag is checked under the dongle mutex, matching set_stop(), so
 * no wake-up can be lost.
 *
 * Args:
 *     coder: Coder that wants the dongle.
 *     dongle: One of the coder's two dongles.
 *
 * Returns:
 *     0 once the dongle is held, 1 if the simulation stopped (not held).
 */
static int	take_one(t_coder *coder, t_dongle *dongle)
{
	struct timespec	ts;

	pthread_mutex_lock(&dongle->mtx);
	heap_push(&dongle->queue, make_request(coder));
	while (!can_take(coder, dongle) && !sim_stopped(coder->sim))
	{
		if (dongle->in_use || elapsed_ms(coder->sim) >= dongle->available_at)
			pthread_cond_wait(&dongle->cond, &dongle->mtx);
		else
		{
			ms_to_timespec(coder->sim->start + dongle->available_at, &ts);
			pthread_cond_timedwait(&dongle->cond, &dongle->mtx, &ts);
		}
	}
	if (sim_stopped(coder->sim))
	{
		heap_remove(&dongle->queue, coder->id);
		pthread_mutex_unlock(&dongle->mtx);
		return (1);
	}
	heap_pop(&dongle->queue, NULL);
	dongle->in_use = 1;
	pthread_mutex_unlock(&dongle->mtx);
	log_state(coder, "has taken a dongle");
	return (0);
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
 * Takes both dongles of a coder, always the lower-address one first.
 *
 * Every coder follows the same global order, which breaks the circular
 * wait condition of Coffman, so no deadlock is possible. With a single
 * coder both pointers are the same dongle: the second take sleeps until
 * the simulation stops, so the coder never compiles, as required. If the
 * second take is cut by a stop, the first dongle is released before
 * returning, so the coder never leaves holding a dongle.
 *
 * Args:
 *     coder: Coder that wants to compile.
 *
 * Returns:
 *     0 with both dongles held, 1 if the simulation stopped (none held).
 */
int	take_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	first = coder->left;
	second = coder->right;
	if (coder->right < coder->left)
	{
		first = coder->right;
		second = coder->left;
	}
	if (take_one(coder, first))
		return (1);
	if (take_one(coder, second))
	{
		release_one(coder, first);
		return (1);
	}
	return (0);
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
