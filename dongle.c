/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rovnania <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 14:39:10 by rovnania          #+#    #+#             */
/*   Updated: 2026/12/06 17:21:51 by rovnania         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	can_grant(t_coder *c, long now)
{
	t_dongle	*l;
	t_dongle	*r;

	l = c->left;
	r = c->right;
	return (l != r && !l->held && !r->held && !l->claimed && !r->claimed
		&& now >= l->available_at && now >= r->available_at);
}

static void	grant_pair(t_coder *c)
{
	c->left->held = 1;
	c->right->held = 1;
	c->granted = 1;
	pthread_cond_signal(&c->ready);
}

static void	restore_waiters(t_heap *q, int start, int end)
{
	t_coder	*c;

	while (start < end)
	{
		c = q->arr[start++];
		c->left->claimed = 0;
		c->right->claimed = 0;
		heap_push(q, c);
	}
}

/* Only the scheduler mutex protects the heap and all dongle state. */
/* Temporarily store blocked requests in the unused tail of the heap. */
void	dispatch(t_sim *sim)
{
	t_heap	*q;
	t_coder	*c;
	int		end;
	int		start;
	long	now;

	q = &sim->queue;
	now = now_ms(sim->time_of_start);
	end = q->size;
	start = end;
	while (q->size)
	{
		c = heap_pop(q);
		if (can_grant(c, now))
			grant_pair(c);
		else
		{
			c->left->claimed = 1;
			c->right->claimed = 1;
			q->arr[--start] = c;
		}
	}
	restore_waiters(q, start, end);
}

void	release_dongles(t_coder *c, t_sim *sim)
{
	long	until;
	int		i;
	int		n;

	pthread_mutex_lock(&sim->schedule_mutex);
	until = now_ms(sim->time_of_start) + sim->args->dongle_cooldown;
	c->left->held = 0;
	c->right->held = 0;
	c->left->available_at = until;
	c->right->available_at = until;
	n = sim->args->n_of_coders;
	i = c->id - 1;
	pthread_cond_signal(&sim->coders[(i + 1) % n].ready);
	pthread_cond_signal(&sim->coders[(i + (long)n - 1) % n].ready);
	pthread_mutex_unlock(&sim->schedule_mutex);
}
