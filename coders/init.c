/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 10:39:18 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/03 01:53:06 by alvicent         ###   ########.fr       */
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

static	int	init_one_dongle(t_dongle *dongle)
{
	if (pthread_mutex_init(&dongle->mtx, NULL) != 0)
		return (-1);
	if (pthread_cond_init(&dongle->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&dongle->mtx);
		return (-1);
	}
	if (heap_init(&dongle->queue, QUEUE_CAP) != 0)
	{
		pthread_cond_destroy(&dongle->cond);
		pthread_mutex_destroy(&dongle->mtx);
		return (-1);
	}
	dongle->in_use = 0;
	dongle->available_at = 0;
	return (0);
}

static	int	init_dongles(t_sim *sim)
{
	int	i;
	int	n;

	n = sim->p.n_coders;
	sim->dongles = malloc(sizeof(*sim->dongles) * n);
	if (!sim->dongles)
		return (print_error("failed to allocate the dongles"));
	i = 0;
	while (i < n)
	{
		if (init_one_dongle(&sim->dongles[i]) != 0)
			break ;
		i++;
	}
	if (i == n)
		return (0);
	destroy_dongles(sim, i);
	return (print_error("failed to initialize the dongles"));
}

static	int	init_coders(t_sim *sim)
{
	int	n;
	int	i;

	n = sim->p.n_coders;
	sim->coders = malloc(sizeof(*sim->coders) * n);
	if (!sim->coders)
		return (print_error("failed to allocate the coders"));
	i = 0;
	while (i < n)
	{
		if (pthread_mutex_init(&sim->coders[i].data_mtx, NULL) != 0)
			break ;
		sim->coders[i].id = i + 1;
		sim->coders[i].last_compile = 0;
		sim->coders[i].compiles = 0;
		sim->coders[i].sim = sim;
		sim->coders[i].left = &sim->dongles[i];
		sim->coders[i].right = &sim->dongles[(i + 1) % n];
		i++;
	}
	if (i == n)
		return (0);
	destroy_coders(sim, i);
	return (print_error("failed to initialize the coders"));
}

int	init_sim(t_sim *sim, t_params *p)
{
	memset(sim, 0, sizeof(*sim));
	sim->p = *p;
	if (init_sim_mutexes(sim) != 0)
		return (-1);
	if (init_dongles(sim) != 0)
	{
		destroy_sim_mutexes(sim);
		return (-1);
	}
	if (init_coders(sim) != 0)
	{
		destroy_dongles(sim, sim->p.n_coders);
		destroy_sim_mutexes(sim);
		return (-1);
	}
	return (0);
}
