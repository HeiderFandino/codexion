/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler_deadline.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 19:46:57 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/03 19:47:01 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	requests_overlap(t_simulation *sim,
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

static int	deadline_conflict(t_simulation *sim, int index,
		int coder_index, long long now)
{
	t_coder		*coder;
	t_request	other;
	long long	deadline;

	coder = &sim->coders[coder_index];
	if (coder == sim->heap.requests[index].coder
		|| coder->times_compiled >= sim->compiles_required)
		return (0);
	deadline = coder->compile_start + sim->time_to_burnout;
	if (deadline > sim->heap.requests[index].deadline)
		return (0);
	if (deadline == sim->heap.requests[index].deadline
		&& coder->id_coder
		> sim->heap.requests[index].coder->id_coder)
		return (0);
	other.coder = coder;
	return (requests_overlap(sim, &sim->heap.requests[index], &other)
		&& now + sim->time_to_compile
		+ sim->dongle_cooldown >= deadline);
}

int	urgent_coder_needs_dongle(t_simulation *sim,
		int index, long long now)
{
	int	i;

	i = 0;
	while (i < sim->number_of_coders)
	{
		if (deadline_conflict(sim, index, i, now))
			return (1);
		i++;
	}
	return (0);
}
