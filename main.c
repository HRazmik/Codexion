/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rovnania <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/26 15:17:28 by rovnania          #+#    #+#             */
/*   Updated: 2026/12/07 19:02:47 by rovnania         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	run_sim(t_sim *sim, pthread_t *threads)
{
	int			i;
	int			failed;
	pthread_t	monitor;

	if (pthread_create(&monitor, NULL, supervisor_function, sim))
		return (1);
	i = 0;
	while (i < sim->args->n_of_coders)
	{
		if (pthread_create(&threads[i], NULL, coder_function, &sim->coders[i]))
			break ;
		i++;
	}
	failed = (i != sim->args->n_of_coders);
	if (failed)
		stop_sim(sim, 0);
	while (i > 0)
		pthread_join(threads[--i], NULL);
	pthread_join(monitor, NULL);
	return (failed);
}

int	main(int argc, char *argv[])
{
	t_args		args;
	t_sim		*sim;
	pthread_t	*threads;
	int			status;

	if (args_vallidation(argc, argv, &args) || !args.n_of_coders)
		return (1);
	sim = init_sim(&args);
	if (!sim)
		return (1);
	threads = malloc(args.n_of_coders * sizeof(pthread_t));
	status = 1;
	if (threads)
		status = run_sim(sim, threads);
	free(threads);
	destroy_sim(sim);
	return (status);
}
