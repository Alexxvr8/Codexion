/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 10:20:39 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/04 02:41:46 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
 * Entry point: parse, build the simulation, run it and clean up.
 *
 * Args:
 *     argc: Number of arguments, program name included.
 *     argv: Program name followed by the eight simulation arguments.
 *
 * Returns:
 *     0 on success, 1 on invalid input or setup failure.
 */
int	main(int argc, char **argv)
{
	t_params	p;
	t_sim		sim;

	if (parse_args(argc, argv, &p))
		return (1);
	if (init_sim(&sim, &p))
		return (1);
	if (start_threads(&sim))
	{
		cleanup_sim(&sim);
		return (1);
	}
	precise_sleep(&sim, 1000);
	set_stop(&sim);
	join_threads(&sim);
	cleanup_sim(&sim);
	return (0);
}
