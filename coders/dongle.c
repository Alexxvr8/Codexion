/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 02:57:42 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/05 04:24:10 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Returns 1 if the dongle is free and out of cooldown (mutex held), else 0. */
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
