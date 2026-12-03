/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 10:20:39 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/03 01:49:56 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_params	p;
	t_sim		sim;
	int			i;

	if (parse_args(argc, argv, &p))
		return (1);
	if (init_sim(&sim, &p))
		return (1);
	i = 0;
	while (i < p.n_coders)
	{
		printf("El coder %i tiene izquierdo %ld y derecho %ld\n",
			sim.coders[i].id,
			sim.coders[i].left - sim.dongles,
			sim.coders[i].right - sim.dongles);
		i++;
	}
	cleanup_sim(&sim);
	return (0);
}
