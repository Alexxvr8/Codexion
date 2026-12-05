/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 11:22:36 by alvicent          #+#    #+#             */
/*   Updated: 2026/12/05 02:57:41 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
 * Initializes an empty priority queue able to hold up to cap entries.
 *
 * Every field is reset before allocating, so the queue is left in a valid
 * state even on failure and heap_free() can always be called on it. The
 * capacity is only stored once the allocation has succeeded.
 *
 * Args:
 *     heap: Queue to initialize. Must not be NULL.
 *     cap: Maximum number of entries. Must be at least 1.
 *
 * Returns:
 *     0 on success, -1 if cap is invalid or the allocation fails. Prints
 *     nothing: reporting the error is left to the caller.
 */
int	heap_init(t_heap *heap, int cap)
{
	heap->data = NULL;
	heap->cap = 0;
	heap->size = 0;
	if (cap < 1)
		return (-1);
	heap->data = malloc(sizeof(*(heap->data)) * cap);
	if (!heap->data)
		return (-1);
	heap->cap = cap;
	return (0);
}

/*
 * Releases the queue storage and resets it to an empty, unallocated state.
 *
 * Idempotent: data is set back to NULL, so calling it twice, on a queue
 * whose heap_init() failed, or with a NULL heap is safe.
 *
 * Args:
 *     heap: Queue to release. May be NULL.
 */
void	heap_free(t_heap *heap)
{
	if (!heap)
		return ;
	free(heap->data);
	heap->data = NULL;
	heap->cap = 0;
	heap->size = 0;
}

int	heap_push(t_heap *heap, t_entry entry)
{
	if (heap->size == heap->cap)
		return (-1);
	heap->data[heap->size] = entry;
	heap->size++;
	sift_up(heap, heap->size - 1);
	return (0);
}

int	heap_pop(t_heap *heap, t_entry *out)
{
	if (heap->size == 0)
		return (-1);
	if (out != NULL)
		*out = heap->data[0];
	heap->data[0] = heap->data[heap->size - 1];
	heap->size--;
	sift_down(heap, 0);
	return (0);
}

int	heap_remove(t_heap *heap, int id)
{
	int	i;

	i = 0;
	while (i < heap->size && heap->data[i].id != id)
		i++;
	if (i == heap->size)
		return (-1);
	heap->data[i] = heap->data[heap->size - 1];
	heap->size--;
	if (i < heap->size)
	{
		sift_up(heap, i);
		sift_down(heap, i);
	}
	return (0);
}
