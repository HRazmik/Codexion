/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rovnania <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:22:58 by rovnania          #+#    #+#             */
/*   Updated: 2026/12/17 17:46:47 by rovnania         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	init_heap(t_heap *heap, t_algoritm scheduler,
		t_coder **storage, int capacity)
{
	heap->arr = storage;
	heap->capacity = capacity;
	heap->size = 0;
	heap->scheduler = scheduler;
	heap->next_ticket = 0;
}

static int	coder_less(t_coder *a, t_coder *b, t_algoritm scheduler)
{
	if (scheduler == EDF && a->edf_key != b->edf_key)
		return (a->edf_key < b->edf_key);
	return (a->fifo_key < b->fifo_key);
}

int	heap_push(t_heap *h, t_coder *coder)
{
	int	i;
	int	parent;

	if (!coder || h->size >= h->capacity)
		return (1);
	i = h->size++;
	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!coder_less(coder, h->arr[parent], h->scheduler))
			break ;
		h->arr[i] = h->arr[parent];
		i = parent;
	}
	h->arr[i] = coder;
	return (0);
}

t_coder	*heap_peek(t_heap *heap)
{
	if (!heap->size)
		return (NULL);
	return (heap->arr[0]);
}

t_coder	*heap_pop(t_heap *h)
{
	t_coder	*root;
	t_coder	*last;
	int		i;
	int		child;

	root = heap_peek(h);
	if (!root)
		return (NULL);
	last = h->arr[--h->size];
	i = 0;
	while (i < h->size / 2)
	{
		child = 2 * i + 1;
		if (child + 1 < h->size
			&& coder_less(h->arr[child + 1], h->arr[child], h->scheduler))
			child++;
		if (!coder_less(h->arr[child], last, h->scheduler))
			break ;
		h->arr[i] = h->arr[child];
		i = child;
	}
	h->arr[i] = last;
	h->arr[h->size] = NULL;
	return (root);
}
