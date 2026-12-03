/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:01:44 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/02 12:35:51 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_resources(t_simulation *sim)
{
	sim->coders = malloc(sizeof(t_coder) * sim->number_of_coders);
	if (!sim->coders)
		return (1);
	sim->dongles = malloc(sizeof(t_dongle) * sim->number_of_coders);
	if (!sim->dongles)
	{
		free(sim->coders);
		sim->coders = NULL;
		return (1);
	}
	return (0);
}

void	init_config(char **argv, t_simulation *sim)
{
	sim->finish = 0;
	sim->next_sequence = 0;
	sim->heap.requests = NULL;
	sim->number_of_coders = atoi(argv[1]);
	sim->time_to_burnout = atoi(argv[2]);
	sim->time_to_compile = atoi(argv[3]);
	sim->time_to_debug = atoi(argv[4]);
	sim->time_to_refactor = atoi(argv[5]);
	sim->compiles_required = atoi(argv[6]);
	sim->dongle_cooldown = atoi(argv[7]);
}

void	init_coders(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->number_of_coders)
	{
		sim->coders[i].times_compiled = 0;
		sim->coders[i].id_coder = i + 1;
		sim->coders[i].compile_start = sim->start_time;
		sim->coders[i].sim = sim;
		sim->coders[i].granted = 0;
		i++;
	}
}

int	init_dongles(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->number_of_coders)
	{
		sim->dongles[i].in_use = 0;
		sim->dongles[i].last_release_ms = 0;
		if (pthread_mutex_init(&sim->dongles[i].mutex, NULL) != 0)
		{
			while (--i >= 0)
				pthread_mutex_destroy(&sim->dongles[i].mutex);
			return (1);
		}
		i++;
	}
	return (0);
}

int	init_simulation(t_simulation *sim)
{
	if (init_resources(sim))
		return (1);
	if (init_dongles(sim))
	{
		free(sim->coders);
		free(sim->dongles);
		return (1);
	}
	if (init_heap_and_time(sim))
	{
		free(sim->heap.requests);
		destroy_dongles(sim);
		return (1);
	}
	if (init_sync(sim))
	{
		free(sim->heap.requests);
		destroy_dongles(sim);
		return (1);
	}
	init_coders(sim);
	return (0);
}
