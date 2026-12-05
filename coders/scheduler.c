/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 02:59:41 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/05 03:07:57 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static long	next_ticket(t_sim *sim)
{
	long	seq;

	pthread_mutex_lock(&sim->seq_mtx);
	seq = sim->seq;
	sim->seq++;
	pthread_mutex_unlock(&sim->seq_mtx);
	return (seq);
}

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
