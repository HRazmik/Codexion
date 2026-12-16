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

t_sim	*init_sim(t_args *args)
{
	t_sim	*sim;

	sim = malloc(sizeof(t_sim));
	sim->args = args;
	pthread_mutex_init(&sim->stop_mutex, NULL);
	pthread_mutex_init(&sim->log_mutex, NULL);
	gettimeofday(&sim->time_of_start, NULL);
	sim->dongles = (t_dongle *)malloc(sizeof(t_dongle) * args->n_of_coders);
	sim->coders = (t_coder *)malloc(sizeof(t_coder) * args->n_of_coders);
	sim->finished_coders = 0;
	sim->stop = 0;
	if (init_dongles(sim->dongles, args->n_of_coders))
		return (write(1, "ERROR\n", 6), NULL);
	if (init_coders(sim->coders, args, sim->dongles, sim))
		return (write(1, "ERROR\n", 6), NULL);
	sim->stop = 0;
	return (sim);
}
void destroy_sim(t_sim * sim)
{
	int	i;

	i = 0;
	pthread_mutex_destroy(&sim->stop_mutex);
	pthread_mutex_destroy(&sim->log_mutex);
	while(i < sim->args->n_of_coders)
		pthread_mutex_destroy(&sim->coders[i].mutex);
	destroy_dongles(sim->args->n_of_coders, sim->dongles);
	free(sim->coders);
	free(sim->dongles);
	free(sim);
}
