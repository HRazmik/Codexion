/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   supervisor.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rovnania <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 14:25:01 by rovnania          #+#    #+#             */
/*   Updated: 2026/12/07 17:04:10 by rovnania         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	is_stopped(t_sim *sim)
{
	int	s;

	pthread_mutex_lock(&sim->stop_mutex);
	s = sim->stop;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (s);
}

void	stop_sim(t_sim *sim, int burned_out_id)
{
	int	i;

	i = 0;
	pthread_mutex_lock(&sim->log_mutex);
	pthread_mutex_lock(&sim->stop_mutex);
	if (!sim->stop)
	{
		sim->stop = 1;
		if (burned_out_id > 0)
			printf("%ld %d burned out\n", now_ms(sim->time_of_start),
				burned_out_id);
	}
	pthread_mutex_unlock(&sim->stop_mutex);
	pthread_mutex_unlock(&sim->log_mutex);
	while (i < sim->args->n_of_coders)
	{
		pthread_mutex_lock(&sim->dongles[i].mutex);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].mutex);
		i++;
	}
}

static int	all_coders_finished(t_sim *sim)
{
	int	done;

	pthread_mutex_lock(&sim->stop_mutex);
	done = (sim->finished_coders == sim->args->n_of_coders);
	pthread_mutex_unlock(&sim->stop_mutex);
	return (done);
}

static int	coder_is_done(t_coder *c)
{
	int	done;

	pthread_mutex_lock(&c->mutex);
	done = (c->completed >= c->sim->args->n_of_compiles_required);
	pthread_mutex_unlock(&c->mutex);
	return (done);
}

static long	coder_last_compile(t_coder *c)
{
	struct timeval	t;

	pthread_mutex_lock(&c->mutex);
	t = c->time_last_comp;
	pthread_mutex_unlock(&c->mutex);
	return (now_ms(t));
}

void	*supervisor_function(void *arg)
{
	t_sim	*sim;
	int		i;

	sim = (t_sim *)arg;
	while (!is_stopped(sim))
	{
		i = 0;
		while (i < sim->args->n_of_coders)
		{
			if (!coder_is_done(&sim->coders[i])
				&& coder_last_compile(&sim->coders[i]) > sim->args->t_to_burnout)
				return (stop_sim(sim, sim->coders[i].id), NULL);
			i++;
		}
		if (all_coders_finished(sim))
		{
			stop_sim(sim, 0);
			return (NULL);
		}
		usleep(1000);
	}
	return (NULL);
}
