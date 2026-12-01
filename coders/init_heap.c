/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_heap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:26:09 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/01 19:36:05 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_heap(t_simulation *sim)
{
	sim->heap.size = 0;
	sim->heap.capacity = sim->number_of_coders;
	sim->heap.requests = malloc(sizeof(t_request)
			* sim->heap.capacity);
	if (!sim->heap.requests)
		return (1);
	return (0);
}

int	init_heap_and_time(t_simulation *sim)
{
	if (init_heap(sim))
		return (1);
	sim->start_time = get_time_ms();
	if (sim->start_time == -1)
		return (1);
	return (0);
}
