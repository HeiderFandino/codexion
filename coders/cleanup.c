/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:33:47 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/01 19:32:53 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	destroy_dongles(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->number_of_coders)
	{
		pthread_mutex_destroy(&sim->dongles[i].mutex);
		i++;
	}
	free(sim->coders);
	free(sim->dongles);
}

void	destroy_simulation(t_simulation *sim)
{
	pthread_cond_destroy(&sim->cond);
	pthread_mutex_destroy(&sim->mutex);
	free(sim->heap.requests);
	destroy_dongles(sim);
}
