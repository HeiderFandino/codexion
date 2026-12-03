/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:12:40 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/02 12:35:37 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	request_has_priority(t_request *a, t_request *b,
		t_scheduler scheduler)
{
	if (scheduler == FIFO)
		return (a->sequence < b->sequence);
	if (a->deadline != b->deadline)
		return (a->deadline < b->deadline);
	return (a->sequence < b->sequence);
}

int	heap_push(t_heap *heap, t_request request,
		t_scheduler scheduler)
{
	int			i;
	int			parent;
	t_request	temp;

	if (heap->size >= heap->capacity)
		return (1);
	i = heap->size;
	heap->requests[i] = request;
	heap->size++;
	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!request_has_priority(&heap->requests[i],
				&heap->requests[parent], scheduler))
			break ;
		temp = heap->requests[i];
		heap->requests[i] = heap->requests[parent];
		heap->requests[parent] = temp;
		i = parent;
	}
	return (0);
}

static void	heap_sift_down(t_heap *heap, int i, t_scheduler scheduler)
{
	int			left;
	int			best;
	t_request	temp;

	while (2 * i + 1 < heap->size)
	{
		left = 2 * i + 1;
		best = left;
		if (left + 1 < heap->size
			&& request_has_priority(&heap->requests[left + 1],
				&heap->requests[left], scheduler))
			best = left + 1;
		if (!request_has_priority(&heap->requests[best],
				&heap->requests[i], scheduler))
			break ;
		temp = heap->requests[i];
		heap->requests[i] = heap->requests[best];
		heap->requests[best] = temp;
		i = best;
	}
}

int	heap_pop(t_heap *heap, t_request *result,
		t_scheduler scheduler)
{
	if (heap->size == 0)
		return (1);
	*result = heap->requests[0];
	heap->size--;
	if (heap->size > 0)
	{
		heap->requests[0] = heap->requests[heap->size];
		heap_sift_down(heap, 0, scheduler);
	}
	return (0);
}

int	heap_remove_at(t_heap *heap, int index, t_request *result,
		t_scheduler scheduler)
{
	int			parent;
	t_request	temp;

	if (index < 0 || index >= heap->size)
		return (1);
	*result = heap->requests[index];
	heap->size--;
	if (index == heap->size)
		return (0);
	heap->requests[index] = heap->requests[heap->size];
	while (index > 0)
	{
		parent = (index - 1) / 2;
		if (!request_has_priority(&heap->requests[index],
				&heap->requests[parent], scheduler))
			break ;
		temp = heap->requests[index];
		heap->requests[index] = heap->requests[parent];
		heap->requests[parent] = temp;
		index = parent;
	}
	heap_sift_down(heap, index, scheduler);
	return (0);
}
