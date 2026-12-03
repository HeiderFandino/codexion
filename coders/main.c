/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelona.co> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:01:44 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/02 12:39:57 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	run_simulation(t_simulation *sim)
{
	pthread_t	monitor;
	int			result;

	if (pthread_create(&monitor, NULL, monitor_routine, sim) != 0)
		return (1);
	result = create_coder_threads(sim);
	pthread_mutex_lock(&sim->mutex);
	sim->finish = 1;
	pthread_cond_broadcast(&sim->cond);
	pthread_mutex_unlock(&sim->mutex);
	if (pthread_join(monitor, NULL) != 0)
		result = 1;
	return (result);
}

int	main(int argc, char **argv)
{
	t_simulation	sim;

	if (argc != 9)
		return (printf("Error: expected 8 arguments\n"), 1);
	if (arguments_valid(argv))
		return (1);
	init_config(argv, &sim);
	if (scheduler_valid(argv, &sim.scheduler))
		return (1);
	if (init_simulation(&sim))
		return (printf("Error: initialization failed\n"), 1);
	if (run_simulation(&sim))
	{
		destroy_simulation(&sim);
		return (printf("Error: simulation failed\n"), 1);
	}
	destroy_simulation(&sim);
	return (0);
}
