/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 10:20:39 by alvicent          #+#    #+#             */
/*   Updated: 2026/11/18 11:59:00 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_params	p;

	if (parse_args(argc, argv, &p))
		return (1);
	printf("number of coders %d\n", p.n_coders);
	printf("time to burnout %ld\n", p.t_burnout);
	printf("time to compile %ld\n", p.t_compile);
	printf("time to debug %ld\n", p.t_debug);
	printf("time to refactor %ld\n", p.t_refactor);
	printf("number of compiles required %d\n", p.n_compiles);
	printf("dongle cooldown %ld\n", p.cooldown);
	printf("fifo|edf %d\n", p.sched);
	return (0);
}
