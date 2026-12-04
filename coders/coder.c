/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 01:17:19 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/04 02:26:48 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	do_phase(t_coder *coder, const char *msg, long ms)
{
	log_state(coder, msg);
	return (precise_sleep(coder->sim, ms));
}

static int	do_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->data_mtx);
	coder->last_compile = elapsed_ms(coder->sim);
	pthread_mutex_unlock(&coder->data_mtx);
	log_state(coder, "is compiling");
	if (precise_sleep(coder->sim, coder->sim->p.t_compile) == 1)
		return (1);
	pthread_mutex_lock(&coder->data_mtx);
	coder->compiles += 1;
	pthread_mutex_unlock(&coder->data_mtx);
	return (0);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	while (!sim_stopped(coder->sim))
	{
		if (do_compile(coder) == 1)
			break ;
		if (do_phase(coder, "is debugging", coder->sim->p.t_debug) == 1)
			break ;
		if (do_phase(coder, "is refactoring", coder->sim->p.t_refactor) == 1)
			break ;
	}
	return (NULL);
}
