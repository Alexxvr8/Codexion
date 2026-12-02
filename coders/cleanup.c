/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 11:52:52 by alvicent          #+#    #+#             */
/*   Updated: 2026/11/25 10:36:40 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	destroy_dongles(t_sim *sim, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		heap_free(&sim->dongles[i].queue);
		pthread_cond_destroy(&sim->dongles[i].cond);
		pthread_mutex_destroy(&sim->dongles[i].mtx);
		i++;
	}
	free(sim->dongles);
	sim->dongles = NULL;
}

void	destroy_coders(t_sim *sim, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_mutex_destroy(&sim->coders[i].data_mtx);
		i++;
	}
	free(sim->coders);
	sim->coders = NULL;
}

void	destroy_sim_mutexes(t_sim *sim)
{
	pthread_mutex_destroy(&sim->seq_mtx);
	pthread_mutex_destroy(&sim->log_mtx);
	pthread_mutex_destroy(&sim->stop_mtx);
}

void	cleanup_sim(t_sim *sim)
{
	destroy_coders(sim, sim->p.n_coders);
	destroy_dongles(sim, sim->p.n_coders);
	destroy_sim_mutexes(sim);
}
