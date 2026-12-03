/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 02:56:42 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/03 03:34:46 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
 * Returns the current wall-clock time in milliseconds since the Epoch.
 *
 * Returns:
 *     Absolute time in ms. gettimeofday() cannot fail with these
 *     arguments, so its return value is not checked.
 */
long	now_ms(void)
{
	struct timeval	now;

	gettimeofday(&now, NULL);
	return ((now.tv_sec * 1000) + (now.tv_usec / 1000));
}

/*
 * Returns the milliseconds elapsed since the simulation started.
 *
 * start is written once before any thread exists and is read-only
 * afterwards, so it needs no mutex.
 *
 * Args:
 *     sim: Simulation whose start time is used.
 *
 * Returns:
 *     Elapsed time in ms, used as the timestamp of every log line.
 */
long	elapsed_ms(t_sim *sim)
{
	return (now_ms() - sim->start);
}

/*
 * Sleeps for ms milliseconds in short steps, stopping early on demand.
 *
 * The wake-up time is computed once, so delays do not accumulate, and
 * usleep() is only called for SLEEP_STEP_US at a time: a single long
 * usleep() would overshoot and could not notice the end of the simulation.
 *
 * Args:
 *     sim: Simulation whose stop flag is checked on every step.
 *     ms: Duration in ms. 0 returns immediately.
 *
 * Returns:
 *     0 if the full duration elapsed, 1 if the simulation stopped first.
 */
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

/*
 * Converts an absolute time in ms into a timespec for timed waits.
 *
 * pthread_cond_timedwait() expects an absolute deadline, not a duration,
 * and tv_nsec must stay below one second.
 *
 * Args:
 *     ms: Absolute time in ms since the Epoch (e.g. start + available_at).
 *     ts: Struct filled with whole seconds and the remaining nanoseconds.
 */
void	ms_to_timespec(long ms, struct timespec *ts)
{
	ts->tv_sec = ms / 1000;
	ts->tv_nsec = (ms % 1000) * 1000000;
}
