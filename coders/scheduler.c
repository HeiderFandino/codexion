/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   submit_request.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:13:09 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/02 13:13:12 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	submit_request(t_simulation *sim, t_request request)
{
	int	result;

	if (pthread_mutex_lock(&sim->mutex) != 0)
		return (1);
	result = heap_push(&sim->heap, request, sim->scheduler);
	pthread_mutex_unlock(&sim->mutex);
	return (result);
}

int	take_request(t_simulation *sim, t_request *request)
{
	int	result;

	if (pthread_mutex_lock(&sim->mutex) != 0)
		return (1);
	result = heap_pop(&sim->heap, request, sim->scheduler);
	pthread_mutex_unlock(&sim->mutex);
	return (result);
}
