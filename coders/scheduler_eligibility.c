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

static int	requests_overlap(t_simulation *sim,
		t_request *a, t_request *b)
{
	int	first_a;
	int	first_b;
	int	n;

	n = sim->number_of_coders;
	first_a = a->coder->id_coder - 1;
	first_b = b->coder->id_coder - 1;
	return (first_a == first_b
		|| first_a == (first_b + 1) % n
		|| (first_a + 1) % n == first_b
		|| (first_a + 1) % n == (first_b + 1) % n);
}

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

static int	request_can_run(t_simulation *sim, int index, long long now)
{
	t_request	*request;
	t_request	*other;
	int			i;
	int			status;

	status = request_resources_available(sim, index, now);
	if (status != 1)
		return (status);
	request = &sim->heap.requests[index];
	i = -1;
	while (++i < sim->heap.size)
	{
		other = &sim->heap.requests[i];
		if (i != index && request_has_priority(other,
				request, sim->scheduler)
			&& requests_overlap(sim, request, other))
			return (0);
	}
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
