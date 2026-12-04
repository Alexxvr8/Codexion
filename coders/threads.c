/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 02:06:38 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/04 02:26:08 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	join_coders(t_sim *sim, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
}

int	start_threads(t_sim *sim)
{
	int	i;

	sim->start = now_ms();
	i = 0;
	while (i < sim->p.n_coders)
	{
		if (pthread_create(
				&sim->coders[i].thread,
				NULL,
				coder_routine,
				&sim->coders[i]
			) != 0)
			break ;
		i++;
	}
	if (i == sim->p.n_coders)
		return (0);
	set_stop(sim);
	join_coders(sim, i);
	return (print_error("failed to create the coder threads"));
}

void	join_threads(t_sim *sim)
{
	join_coders(sim, sim->p.n_coders);
}
