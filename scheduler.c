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

static void	wait_until(t_sim *sim, t_dongle *d, long until_ms)
{
	struct timespec	ts;
	
	ts.tv_sec = sim->time_of_start.tv_sec + until_ms / 1000;
	ts.tv_nsec = sim->time_of_start.tv_usec * 1000L
		+ (until_ms % 1000) * 1000000L;
	ts.tv_sec += ts.tv_nsec / 1000000000L;
	ts.tv_nsec %= 1000000000L;
	pthread_cond_timedwait(&d->cond, &d->mutex, &ts);
}

int	dongle_acquire(t_dongle *d, t_sim *sim)
{
	unsigned long	my;

	pthread_mutex_lock(&d->mutex);
	my = d->next_ticket++;
	while (!is_stopped(sim) && (d->held || my != d->now_serving))
		pthread_cond_wait(&d->cond, &d->mutex);
	while (!is_stopped(sim) && now_ms(sim->time_of_start) < d->available_at)
		{
			wait_until(sim, d, d->available_at);
		}
	if (is_stopped(sim))
	{
		pthread_mutex_unlock(&d->mutex);
		return (0);
	}
	d->held = 1;
	d->now_serving++;
	pthread_mutex_unlock(&d->mutex);
	return (1);
}
