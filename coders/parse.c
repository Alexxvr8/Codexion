/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 10:24:32 by alvicent          #+#    #+#             */
/*   Updated: 2026/11/18 11:56:19 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* Returns 1 if s is non-empty and contains only digits, 0 otherwise. */
static int	is_number(const char *s)
{
	int	i;

	i = 0;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

/* Converts a digit string into *out. Returns 0, or -1 if > INT_MAX. */
static int	to_long(const char *s, long *out)
{
	long	value;
	int		i;

	if (!out)
		return (-1);
	value = 0;
	i = 0;
	while (s[i])
	{
		value = (value * 10) + (s[i] - '0');
		if (value > INT_MAX)
			return (-1);
		i++;
	}
	*out = value;
	return (0);
}

/* Stores FIFO or EDF in *out. Returns 0, or -1 if s is not a scheduler. */
static int	parse_sched(const char *s, t_sched *out)
{
	if (!s || !out)
		return (-1);
	if (strcmp(s, "fifo") == 0)
		*out = FIFO;
	else if (strcmp(s, "edf") == 0)
		*out = EDF;
	else
		return (-1);
	return (0);
}

/* Copies the 7 validated numeric arguments into their params fields. */
static void	fill_params(t_params *p, long *values)
{
	p->n_coders = (int)values[0];
	p->t_burnout = values[1];
	p->t_compile = values[2];
	p->t_debug = values[3];
	p->t_refactor = values[4];
	p->n_compiles = (int)values[5];
	p->cooldown = values[6];
}

/*
 * Validates the program arguments and converts them into params.
 *
 * Args:
 *     argc: Number of arguments, program name included.
 *     argv: Argument strings.
 *     p: Struct filled with the converted values on success.
 *
 * Returns:
 *     0 on success, -1 on invalid input (error already printed).
 */
int	parse_args(int argc, char **argv, t_params *p)
{
	int		i;
	long	values[7];

	if (argc != 9)
		return (print_error("wrong number of arguments (expected 8)"));
	i = 1;
	while (i <= 7)
	{
		if (!is_number(argv[i]))
			return (print_error("arguments must be non-negative integers"));
		if (to_long(argv[i], &values[i - 1]) == -1)
			return (print_error("argument too large (max INT_MAX)"));
		i++;
	}
	if (values[0] == 0)
		return (print_error("number_of_coders must be at least 1"));
	if (parse_sched(argv[8], &p->sched) == -1)
		return (print_error("scheduler must be \"fifo\" or \"edf\""));
	fill_params(p, values);
	return (0);
}
