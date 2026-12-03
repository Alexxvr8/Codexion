/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 11:28:08 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/03 03:56:47 by alvicent         ###   ########.fr       */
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

void	log_state(t_coder *coder, const char *msg)
{
	pthread_mutex_lock(&coder->sim->log_mtx);
	if (!sim_stopped(coder->sim))
		printf("%ld %d %s\n", elapsed_ms(coder->sim), coder->id, msg);
	pthread_mutex_unlock(&coder->sim->log_mtx);
}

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
