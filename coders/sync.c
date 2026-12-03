/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sync.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:59:12 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/03 14:59:14 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_sync(t_simulation *sim)
{
	if (pthread_mutex_init(&sim->mutex, NULL) != 0)
		return (1);
	if (pthread_cond_init(&sim->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->mutex);
		return (1);
	}
	return (0);
}

void	stop_simulation(t_simulation *sim)
{
	if (pthread_mutex_lock(&sim->mutex) != 0)
		return ;
	sim->finish = 1;
	pthread_cond_broadcast(&sim->cond);
	pthread_mutex_unlock(&sim->mutex);
}

int	queue_error(t_simulation *sim)
{
	sim->finish = 1;
	pthread_cond_broadcast(&sim->cond);
	pthread_mutex_unlock(&sim->mutex);
	return (0);
}
