/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rovnania <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 12:48:10 by rovnania          #+#    #+#             */
/*   Updated: 2026/12/06 18:39:41 by rovnania         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	wait_until(t_sim *sim, t_coder *c, long until_ms)
{
	struct timespec	ts;

	ts.tv_sec = sim->time_of_start.tv_sec + until_ms / 1000;
	ts.tv_nsec = sim->time_of_start.tv_usec * 1000L
		+ (until_ms % 1000) * 1000000L;
	ts.tv_sec += ts.tv_nsec / 1000000000L;
	ts.tv_nsec %= 1000000000L;
	pthread_cond_timedwait(&c->ready, &sim->schedule_mutex, &ts);
}

static void	wait_for_pair(t_sim *sim, t_coder *c)
{
	long	until;

	while (!is_stopped(sim) && !c->granted)
	{
		until = c->left->available_at;
		if (c->right->available_at > until)
			until = c->right->available_at;
		if (until > now_ms(sim->time_of_start))
			wait_until(sim, c, until);
		else
		{
			dispatch(sim);
			if (!c->granted)
				pthread_cond_wait(&c->ready, &sim->schedule_mutex);
		}
	}
}

int	coder_take_dongles(t_coder *c, t_sim *sim)
{
	pthread_mutex_lock(&sim->schedule_mutex);
	c->granted = 0;
	c->fifo_key = sim->queue.next_ticket++;
	if (heap_push(&sim->queue, c))
	{
		pthread_mutex_unlock(&sim->schedule_mutex);
		stop_sim(sim, 0);
		return (0);
	}
	wait_for_pair(sim, c);
	pthread_mutex_unlock(&sim->schedule_mutex);
	if (is_stopped(sim))
		return (0);
	log_message(sim, c->id, "has taken a dongle");
	log_message(sim, c->id, "has taken a dongle");
	return (1);
}
