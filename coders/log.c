/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 11:28:08 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/03 02:04:27 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
 * Prints an error message on stderr as "ERROR: <msg>".
 *
 * Always returns -1 so callers can write return (print_error("..."));.
 *
 * Args:
 *     msg: Description of the error, without trailing newline.
 *
 * Returns:
 *     -1, always.
 */
int	print_error(const char *msg)
{
	fprintf(stderr, "ERROR: %s\n", msg);
	return (-1);
}
