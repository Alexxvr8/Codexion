/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 01:56:48 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/05 02:36:47 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	entry_before(t_entry a, t_entry b)
{
	if (a.key < b.key || (a.key == b.key && a.seq < b.seq))
		return (1);
	return (0);
}

void	entry_swap(t_entry *a, t_entry *b)
{
	t_entry	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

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

t_entry	*heap_peek(t_heap *heap)
{
	if (heap->size == 0)
		return (NULL);
	return (&heap->data[0]);
}
