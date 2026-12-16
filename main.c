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

void mem_clean(t_sim *sim, pthread_t	*ths_arr)
{
	sim 
}
int main_utils(t_sim *sim)
{
	int	i;
	pthread_t	*threads_arr;
	pthread_t	threads_supervisor;

	i = 0;
	threads_arr = malloc(sim->args->n_of_coders * sizeof(pthread_t));
	if (!threads_arr)
		return (write(1, "ERROR\n", 6), 1);
	if(pthread_create(&threads_supervisor, NULL, supervisor_function, sim))
		printf("Oh shit here we go again ## \n");
		
	while (i < sim->args->n_of_coders)
	{
		if (pthread_create(&threads_arr[i], NULL, coder_function, &sim->coders[i]))
			printf("Oh shit here we go again ## \n");
		i++;
	}
	i = 0;
	while (i < sim->args->n_of_coders)
	{
		pthread_join(threads_arr[i], NULL);
		i++;
	}
	pthread_join(threads_supervisor, NULL);
		return (free(threads_arr), 0);	
}

int	main(int argc, char *argv[])
{
	int			i;
	t_args		args;
	t_sim		*sim;

	i = 0;
	if (args_vallidation(argc, argv, &args))
		return (1);
	sim = init_sim(&args);
	if (!sim)
		return (1);
	if (main_utils(sim))
		return(prinf("Error\n"), 1);
	destroy_dongles(args.n_of_coders, sim->dongles);
	free(sim->coders);
	return (0);
}

