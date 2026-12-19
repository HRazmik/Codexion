/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rovnania <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 17:15:39 by rovnania          #+#    #+#             */
/*   Updated: 2026/12/07 19:19:19 by rovnania         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_queue(t_sim *sim, t_args *args)
{
	t_coder	**storage;

	storage = malloc(sizeof(t_coder *) * args->n_of_coders);
	if (!storage)
		return (1);
	init_heap(&sim->queue, args->scheduler, storage, args->n_of_coders);
	pthread_mutex_init(&sim->schedule_mutex, NULL);
	memset(sim->dongles, 0, sizeof(t_dongle) * args->n_of_coders);
	return (0);
}

t_sim	*init_sim(t_args *args)
{
	t_sim	*sim;

	sim = malloc(sizeof(t_sim));
	if (!sim)
		return (NULL);
	sim->args = args;
	sim->dongles = malloc(sizeof(t_dongle) * args->n_of_coders);
	sim->coders = malloc(sizeof(t_coder) * args->n_of_coders);
	if (!sim->dongles || !sim->coders || init_queue(sim, args))
		return (free(sim->dongles), free(sim->coders), free(sim), NULL);
	pthread_mutex_init(&sim->stop_mutex, NULL);
	pthread_mutex_init(&sim->log_mutex, NULL);
	sim->finished_coders = 0;
	sim->stop = 0;
	sim->time_of_start = start_timeval();
	init_coders(sim->coders, args, sim->dongles, sim);
	return (sim);
}

void	destroy_sim(t_sim *sim)
{
	int	i;

	i = 0;
	pthread_mutex_destroy(&sim->stop_mutex);
	pthread_mutex_destroy(&sim->log_mutex);
	while (i < sim->args->n_of_coders)
	{
		pthread_cond_destroy(&sim->coders[i].ready);
		pthread_mutex_destroy(&sim->coders[i++].mutex);
	}
	pthread_mutex_destroy(&sim->schedule_mutex);
	free(sim->queue.arr);
	free(sim->dongles);
	free(sim->coders);
	free(sim);
}
