/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 11:22:36 by alvicent          #+#    #+#             */
/*   Updated: 2026/11/20 11:49:19 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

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

void	heap_free(t_heap *heap)
{
	if (!heap)
		return ;
	free(heap->data);
	heap->data = NULL;
	heap->cap = 0;
	heap->size = 0;
}
