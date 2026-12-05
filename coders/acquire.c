/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   acquire.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 04:06:04 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/05 04:41:37 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Pushes one shared request into both dongle queues. */
static void	join_queues(t_coder *coder, t_dongle *a, t_dongle *b)
{
	t_entry	request;

	request = make_request(coder);
	pthread_mutex_lock(&a->mtx);
	heap_push(&a->queue, request);
	pthread_mutex_unlock(&a->mtx);
	pthread_mutex_lock(&b->mtx);
	heap_push(&b->queue, request);
	pthread_mutex_unlock(&b->mtx);
}

/* Withdraws the request from both queues and unlocks them. Returns 1. */
static int	leave_queues(t_coder *coder, t_dongle *a, t_dongle *b)
{
	heap_remove(&a->queue, coder->id);
	heap_remove(&b->queue, coder->id);
	pthread_mutex_unlock(&b->mtx);
	pthread_mutex_unlock(&a->mtx);
	return (1);
}

/* Takes both dongles at once, unlocks them and logs. Returns 0. */
static int	grab_both(t_coder *coder, t_dongle *a, t_dongle *b)
{
	heap_pop(&a->queue, NULL);
	heap_pop(&b->queue, NULL);
	a->in_use = 1;
	b->in_use = 1;
	pthread_mutex_unlock(&b->mtx);
	pthread_mutex_unlock(&a->mtx);
	log_state(coder, "has taken a dongle");
	log_state(coder, "has taken a dongle");
	return (0);
}

/* Waits until both dongles can be taken. Returns 0 if taken, 1 if stopped. */
static int	wait_both(t_coder *coder, t_dongle *a, t_dongle *b)
{
	while (1)
	{
		pthread_mutex_lock(&a->mtx);
		pthread_mutex_lock(&b->mtx);
		if (sim_stopped(coder->sim))
			return (leave_queues(coder, a, b));
		if (can_take(coder, a) && can_take(coder, b))
			return (grab_both(coder, a, b));
		if (!can_take(coder, a))
		{
			pthread_mutex_unlock(&b->mtx);
			wait_dongle(coder, a);
			pthread_mutex_unlock(&a->mtx);
		}
		else
		{
			pthread_mutex_unlock(&a->mtx);
			wait_dongle(coder, b);
			pthread_mutex_unlock(&b->mtx);
		}
	}
}

/*
 * Takes both dongles of a coder at once, or none.
 *
 * A coder never holds one dongle while waiting for the other, which
 * breaks the hold-and-wait condition of Coffman: no deadlock and no
 * waiting chains. The two mutexes are always locked lower address first
 * and only briefly, so locking them cannot deadlock either. The same
 * request is queued on both dongles, so the most urgent waiting coder
 * heads both of its queues and the scheduler is honoured. While blocked,
 * the coder waits on the dongle that fails, keeping its mutex locked from
 * the check to the wait so no wake-up is lost, then relocks both in order.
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
	if (first == second)
		return (solo_dongle(coder, first));
	join_queues(coder, first, second);
	return (wait_both(coder, first, second));
}
