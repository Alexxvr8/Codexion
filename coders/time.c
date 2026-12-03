/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 02:56:42 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/03 03:23:39 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	now_ms(void)
{
	struct timeval	t_now;

	gettimeofday(&t_now, NULL);
	return ((t_now.tv_sec * 1000) + (t_now.tv_usec / 1000));
}

long	elapsed_ms(t_sim *sim)
{
	return (now_ms() - sim->start);
}

int	precise_sleep(t_sim *sim, long ms)
{
	long	wake_time;

	wake_time = now_ms() + ms;
	while (now_ms() < wake_time)
	{
		if (sim_stopped(sim))
			return (1);
		usleep(SLEEP_STEP_US);
	}
	return (0);
}

void	ms_to_timespec(long ms, struct timespec *ts)
{
	ts->tv_sec = ms / 1000;
	ts->tv_nsec = (ms % 1000) * 1000000;
}
