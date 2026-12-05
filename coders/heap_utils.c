/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 01:56:48 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/05 04:40:22 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
 * Orders two requests: lower key first, then lower seq to break ties.
 *
 * The heap knows nothing about FIFO or EDF: the caller chooses the key
 * (arrival ticket or deadline), so one heap serves both schedulers.
 *
 * Args:
 *     a: First request.
 *     b: Second request.
 *
 * Returns:
 *     1 if a must be served before b, 0 otherwise.
 */
int	entry_before(t_entry a, t_entry b)
{
	if (a.key < b.key || (a.key == b.key && a.seq < b.seq))
		return (1);
	return (0);
}

/* Swaps two queue entries in place. */
void	entry_swap(t_entry *a, t_entry *b)
{
	t_entry	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

/*
 * Moves an entry up until its parent is served before it.
 *
 * Args:
 *     heap: Queue to fix.
 *     i: Index of the entry to move up.
 */
void	sift_up(t_heap *heap, int i)
{
	int	father;

	while (i > 0)
	{
		father = (i - 1) / 2;
		if (entry_before(heap->data[i], heap->data[father]) == 0)
			break ;
		entry_swap(&heap->data[i], &heap->data[father]);
		i = father;
	}
}

/*
 * Moves an entry down until no child is served before it.
 *
 * At each level the entry is compared with the more urgent of its two
 * children; children beyond size are ignored.
 *
 * Args:
 *     heap: Queue to fix.
 *     i: Index of the entry to move down.
 */
void	sift_down(t_heap *heap, int i)
{
	int		best;
	int		left;
	int		right;
	t_entry	*data;

	data = heap->data;
	while (1)
	{
		best = i;
		left = 2 * i + 1;
		right = 2 * i + 2;
		if (left < heap->size && entry_before(data[left], data[best]))
			best = left;
		if (right < heap->size && entry_before(data[right], data[best]))
			best = right;
		if (best == i)
			break ;
		entry_swap(&data[i], &data[best]);
		i = best;
	}
}

/*
 * Returns the request served next, without removing it.
 *
 * Args:
 *     heap: Queue to inspect.
 *
 * Returns:
 *     Pointer to the root entry, or NULL if the queue is empty.
 */
t_entry	*heap_peek(t_heap *heap)
{
	if (heap->size == 0)
		return (NULL);
	return (&heap->data[0]);
}
