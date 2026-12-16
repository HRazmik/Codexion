/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rovnania <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 17:32:57 by rovnania          #+#    #+#             */
/*   Updated: 2026/12/07 15:05:27 by rovnania         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_message(t_sim *sim, int id, const char *log)
{
	long	time;

	pthread_mutex_lock(&sim->log_mutex);
	if (!is_stopped(sim))
	{
		time = now_ms(sim->time_of_start);
		printf("%ld %d %s\n", time, id, log);
	}
	pthread_mutex_unlock(&sim->log_mutex);
}

int	init_coders(t_coder *coders, t_args *args, t_dongle *dongles, t_sim *sim)
{
	struct timeval	time;
	int				num_coders;
	int				i;

	time = start_timeval();
	num_coders = args->n_of_coders;
	if (!coders)
		return (1);
	i = 0;
	while (i < num_coders)
	{
		coders[i].id = i + 1;
		coders[i].completed = 0;
		coders[i].args = args;
		coders[i].sim = sim;
		coders[i].time_last_comp = time;
		pthread_mutex_init(&coders[i].mutex, NULL);
		pass_dongles_to_coder(&coders[i], dongles, num_coders, i);
		i++;
	}
	return (0);
}

void	pass_dongles_to_coder(t_coder *coder, t_dongle *dongles, int N, int i)
{
	int	a;
	int	b;

	a = i;
	b = (i + 1) % N;
	if (a < b)
	{
		coder->left = &dongles[a];
		coder->right = &dongles[b];
	}
	else
	{
		coder->left = &dongles[b];
		coder->right = &dongles[a];
	}
}

void	*coder_function(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	while (coder->completed < coder->args->n_of_compiles_required)
	{
		if (is_stopped(coder->sim))
			return (NULL);
		thread_coding(coder, coder->sim);
	}
	pthread_mutex_lock(&coder->sim->stop_mutex);
	(coder->sim)->finished_coders++;
	pthread_mutex_unlock(&coder->sim->stop_mutex);
	return (NULL);
}

void	thread_coding(t_coder *c, t_sim *sim)
{
	if (!coder_take_dongles(c, sim))
		return ;
	pthread_mutex_lock(&c->mutex);
	c->time_last_comp = start_timeval();
	pthread_mutex_unlock(&c->mutex);
	log_message(sim, c->id, "is compiling");
	usleep(sim->args->t_to_compile * 1000);
	pthread_mutex_lock(&c->mutex);
	c->completed++;
	pthread_mutex_unlock(&c->mutex);
	dongle_release(c->left, sim);
	dongle_release(c->right, sim);
	if (is_stopped(sim))
		return ;
	log_message(sim, c->id, "is debugging");
	usleep(c->args->t_to_debug * 1000);
	if (is_stopped(sim))
		return ;
	log_message(sim, c->id, "is refactoring");
	usleep(sim->args->t_to_refactor * 1000);
}
