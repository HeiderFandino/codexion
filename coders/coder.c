/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:18:35 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/02 12:38:42 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	simulation_finished(t_simulation *sim)
{
	int	finished;

	pthread_mutex_lock(&sim->mutex);
	finished = sim->finish;
	pthread_mutex_unlock(&sim->mutex);
	return (finished);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	while (!simulation_finished(coder->sim))
	{
		if (coder->times_compiled >= coder->sim->compiles_required)
			break ;
		if (!coder_cycle(coder))
			break ;
	}
	return (NULL);
}

int	join_coders(t_simulation *sim, int created)
{
	int	i;
	int	error;

	i = 0;
	error = 0;
	while (i < created)
	{
		if (pthread_join(sim->coders[i].coder, NULL) != 0)
			error = 1;
		i++;
	}
	return (error);
}

int	create_coder_threads(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->number_of_coders)
	{
		if (pthread_create(&sim->coders[i].coder, NULL,
				coder_routine, &sim->coders[i]) != 0)
		{
			pthread_mutex_lock(&sim->mutex);
			sim->finish = 1;
			pthread_cond_broadcast(&sim->cond);
			pthread_mutex_unlock(&sim->mutex);
			join_coders(sim, i);
			return (1);
		}
		i++;
	}
	return (join_coders(sim, i));
}
