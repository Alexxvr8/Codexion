/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 02:59:41 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/05 04:40:48 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Returns a unique, increasing arrival ticket (protected by seq_mtx). */
static long	next_ticket(t_sim *sim)
{
	long	seq;

	pthread_mutex_lock(&sim->seq_mtx);
	seq = sim->seq;
	sim->seq++;
	pthread_mutex_unlock(&sim->seq_mtx);
	return (seq);
}

/*
 * Builds the queue request of a coder according to the scheduler.
 *
 * FIFO uses the arrival ticket as key; EDF uses the burnout deadline,
 * last_compile + t_burnout. In both cases the ticket breaks ties. The
 * coder reads its own last_compile without data_mtx: only this thread
 * writes it, so there is no concurrent write to race with.
 *
 * Args:
 *     coder: Coder asking for its dongles.
 *
 * Returns:
 *     The request, with key, seq and coder id filled in.
 */
t_entry	make_request(t_coder *coder)
{
	t_entry	entry;

	entry.id = coder->id;
	entry.seq = next_ticket(coder->sim);
	if (coder->sim->p.sched == FIFO)
		entry.key = entry.seq;
	else
		entry.key = coder->last_compile + coder->sim->p.t_burnout;
	return (entry);
}
