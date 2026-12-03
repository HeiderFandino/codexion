/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:53:08 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/03 15:53:10 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <unistd.h>

static int	register_burnout(t_simulation *sim, int i, long long now)
{
	sim->finish = 1;
	log_event_locked(sim, sim->coders[i].id_coder,
		"burned out", now);
	pthread_cond_broadcast(&sim->cond);
	return (1);
}

static int	check_burnout(t_simulation *sim, long long now)
{
	int			i;
	long long	deadline;

	i = 0;
	while (i < sim->number_of_coders)
	{
		if (sim->coders[i].times_compiled < sim->compiles_required)
		{
			deadline = sim->coders[i].compile_start
				+ sim->time_to_burnout;
			if (now >= deadline)
				return (register_burnout(sim, i, now));
		}
		i++;
	}
	return (0);
}

static int	all_coders_finished(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->number_of_coders)
	{
		if (sim->coders[i].times_compiled < sim->compiles_required)
			return (0);
		i++;
	}
	return (1);
}

void	*monitor_routine(void *arg)
{
	t_simulation	*sim;
	long long		now;

	sim = (t_simulation *)arg;
	while (1)
	{
		pthread_mutex_lock(&sim->mutex);
		now = get_time_ms();
		if (now == -1 || sim->finish || all_coders_finished(sim))
			sim->finish = 1;
		else
			check_burnout(sim, now);
		if (sim->finish)
		{
			pthread_cond_broadcast(&sim->cond);
			pthread_mutex_unlock(&sim->mutex);
			return (NULL);
		}
		pthread_mutex_unlock(&sim->mutex);
		usleep(500);
	}
}
