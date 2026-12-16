/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rovnania <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:22:58 by rovnania          #+#    #+#             */
/*   Updated: 2026/12/16 17:23:48 by rovnania         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
static void	swap(int *a, int *b)
{
	int	tmp;
	tmp = *a;
	*a = *b;
	*b = tmp;
}

static void	min_heapify(t_heap *h, int i)
{
	int	l;
	int	r;
	int	smallest;

	l = i * 2 + 2;
	r = i * 2 + 1;
	smallest = i;
	if (l < h->size && h->arr[l] < h->arr[smallest])
		smallest = l;
	if (r < h->size && h->arr[r] < h->arr[smallest])
		smallest = r;
	if (smallest != i)
	{
		swap(&h->arr[i], &h->arr[smallest]);
		min_heapify(h, smallest);
	}
}

int	init_heap(t_args *args, t_heap *heap)
{
	heap->arr = malloc(args->n_of_coders * sizeof(int));
	if (!heap->arr)
	{
		printf("memory leak\n");
		return (1);
	}
	heap->size = 0;
	heap->capasity = args->n_of_coders;
	return (0);
}

void chose_key(long *key, t_coder *c, t_algoritm alg)
{
	if (alg == EDF)
		*key = c->time_last_comp;
	else
		*key = c->fifo_key;
}
 
void	heap_push(t_heap *h, int k, t_algoritm *alg)
{
	int	i;
	long	key_1;
	long	key_2;
	
	key_1 = 0;
	key_2 = 0;
	if (h->size == h->capasity)
	{
		printf("\nOverflow: Cound not add value");
		return ;
	}
	h->arr[h->size] = k;
	i = h->size;
	h->size++;
	chose_key(&key_1, &h->arr[(i - 1) / 2]);
	chose_key(&key_2, &h->arr[i]);
	while (i != 0 && key_1 > key_2)
	{
		swap(&h->arr[(i - 1) / 2], &h->arr[i]);
		i = (i - 1) / 2;
		chose_key(&key_1, &h->arr[(i - 1) / 2]);
		chose_key(&key_2, &h->arr[i]);
	}
}

int	heap_pop(t_heap *h, )
{
	int	root;
	if (h->size <= 0)
		return (-1);
	if (h->size == 1)
	{
		h->size--;
		return (h->arr[0]);
	}
	root = h->arr[0];
	h->arr[0] = h->arr[h->size - 1];
	h->size--;
	min_heapify(h, 0);
	return (root);
}

int main()
{
	t_args args;
	t_heap h;
	int arr[] = {5, 6, 55, 88, 4, 100, -1, 10};
	args.n_of_coders = 8;
	init_heap(&args, &h);
	for (int i; i < 8; i++)
	{
		heap_push(&h, arr[i]);
		printf("%d\n", arr[i]);
	}
	printf("\n\n");
	int tmp = 0;
	
	for (int i; i < 8; i++)
	{
		tmp = heap_pop(&h);
		printf("%d\n", tmp);
	}
}
