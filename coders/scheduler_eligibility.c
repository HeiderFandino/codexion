/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler_eligibility.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 17:16:22 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/03 17:16:25 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	request_resources_available(t_simulation *sim,
		int index, long long now)
{
	int	first;
	int	second;
	int	status;

	first = sim->heap.requests[index].coder->id_coder - 1;
	second = (first + 1) % sim->number_of_coders;
	if (first == second)
		return (0);
	status = dongle_available(sim, first, now);
	if (status != 1)
		return (status);
	return (dongle_available(sim, second, now));
}

static int	higher_priority_blocks(t_simulation *sim,
		int index, long long now)
{
	t_request	*request;
	t_request	*other;
	int			i;
	int			status;

	request = &sim->heap.requests[index];
	i = -1;
	while (++i < sim->heap.size)
	{
		other = &sim->heap.requests[i];
		if (i != index && request_has_priority(other,
				request, sim->scheduler)
			&& requests_overlap(sim, request, other))
		{
			status = request_resources_available(sim, i, now);
			if (status != 0)
				return (status);
		}
	}
	return (0);
}

static int	request_can_run(t_simulation *sim, int index, long long now)
{
	int	status;

	status = request_resources_available(sim, index, now);
	if (status != 1)
		return (status);
	if (sim->scheduler == EDF
		&& urgent_coder_needs_dongle(sim, index, now))
		return (0);
	status = higher_priority_blocks(sim, index, now);
	if (status == -1)
		return (-1);
	if (status == 1)
		return (0);
	return (1);
}

int	find_eligible_request(t_simulation *sim, long long now)
{
	int	i;
	int	best;
	int	status;

	i = -1;
	best = -1;
	while (++i < sim->heap.size)
	{
		status = request_can_run(sim, i, now);
		if (status == -1)
			return (-2);
		if (status == 1 && (best == -1
				|| request_has_priority(&sim->heap.requests[i],
					&sim->heap.requests[best], sim->scheduler)))
			best = i;
	}
	return (best);
}
