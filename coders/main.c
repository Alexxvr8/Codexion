/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 10:20:39 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/03 04:03:33 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_params	p;
	t_sim		sim;

	if (parse_args(argc, argv, &p))
		return (1);
	if (init_sim(&sim, &p))
		return (1);
	sim.start = now_ms();
	log_state(&sim.coders[0], "has taken a dongle");
	precise_sleep(&sim, 100);
	log_state(&sim.coders[1], "is compiling");
	log_burnout(&sim, 3);
	log_state(&sim.coders[0], "is compiling");
	log_burnout(&sim, 3);
	cleanup_sim(&sim);
	return (0);
}
