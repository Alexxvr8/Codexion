/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 02:57:42 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/04 03:32:13 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	can_take(t_dongle *dongle)
{
	if (dongle->in_use == 0)
		return (1);
	return (0);
}

static int	take_one(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mtx);
	while (!can_take(dongle) && !sim_stopped(coder->sim))
		pthread_cond_wait(&dongle->cond, &dongle->mtx);
	if (sim_stopped(coder->sim))
	{
		pthread_mutex_unlock(&dongle->mtx);
		return (1);
	}
	dongle->in_use = 1;
	pthread_mutex_unlock(&dongle->mtx);
	log_state(coder, "has taken a dongle");
	return (0);
}

static void	release_one(t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mtx);
	dongle->in_use = 0;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mtx);
}

int	take_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	first = coder->left;
	second = coder->right;
	if (coder->right < coder->left)
	{
		first = coder->right;
		second = coder->left;
	}
	if (take_one(coder, first))
		return (1);
	if (take_one(coder, second))
	{
		release_one(second);
		return (1);
	}
	return (0);
}

void	release_dongles(t_coder *coder)
{
	pthread_mutex_lock(&coder->left->mtx);
	coder->left->in_use = 0;
	pthread_cond_broadcast(&coder->left->cond);
	pthread_mutex_unlock(&coder->left->mtx);
	pthread_mutex_lock(&coder->right->mtx);
	coder->right->in_use = 0;
	pthread_cond_broadcast(&coder->right->cond);
	pthread_mutex_unlock(&coder->right->mtx);
}
