/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 10:39:18 by alvicent          #+#    #+#             */
/*   Updated: 2026/11/25 11:20:21 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_sim_mutexes(t_sim *sim)
{
	if (pthread_mutex_init(&sim->stop_mtx, NULL) != 0)
		return (print_error("failed to initialize the stop mutex"));
	if (pthread_mutex_init(&sim->log_mtx, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->stop_mtx);
		return (print_error("failed to initialize the log mutex"));
	}
	if (pthread_mutex_init(&sim->seq_mtx, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->log_mtx);
		pthread_mutex_destroy(&sim->stop_mtx);
		return (print_error("failed to initialize the seq mutex"));
	}
	return (0);
}

static	int init_dongles(t_sim *sim)
{
	int	n;
	int	i;

	n = sim->p.n_coders;
	sim->dongles = malloc(n * sizeof(t_dongle));
	if (!sim->dongles)
		return(print_error("Error in malloc dongles"));
	i = 0;
	while (i < n)
	{
		if (pthread_mutex_init(&sim->dongles[i].mtx, NULL))
			
		if (pthread_cond_init(&sim->dongles[i].cond, NULL))
			return(print_error("Error in init dongle cond"));

		i++;
	}
}