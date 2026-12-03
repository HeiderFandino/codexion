/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler_grant.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 13:04:34 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/03 13:04:37 by hfandino         ###   ########.fr       */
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

static int	request_can_run(t_simulation *sim, int index, long long now)
{
	t_request	*request;
	t_request	*other;
	int			first;
	int			second;
	int			i;

	request = &sim->heap.requests[index];
	first = request->coder->id_coder - 1;
	second = (first + 1) % sim->number_of_coders;
	if (first == second || !dongle_available(sim, first, now)
		|| !dongle_available(sim, second, now))
		return (0);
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

static int	find_eligible_request(t_simulation *sim, long long now)
{
	int	i;
	int	best;

	i = 0;
	best = -1;
	while (i < sim->heap.size)
	{
		if (request_can_run(sim, i, now)
			&& (best == -1 || request_has_priority(
					&sim->heap.requests[i],
					&sim->heap.requests[best], sim->scheduler)))
			best = i;
		i++;
	}
	return (best);
}

static void	complete_grant(t_simulation *sim, int best,
		t_request *result, long long now)
{
	int	coder_index;

	coder_index = sim->heap.requests[best].coder->id_coder - 1;
	reserve_dongles_locked(sim, coder_index, now);
	heap_remove_at(&sim->heap, best, result, sim->scheduler);
	result->coder->granted = 1;
	log_event_locked(sim, result->coder->id_coder,
		"has taken a dongle", now);
	log_event_locked(sim, result->coder->id_coder,
		"has taken a dongle", now);
	pthread_cond_broadcast(&sim->cond);
}

int	grant_pending_request(t_simulation *sim, t_request *result)
{
	int			best;
	long long	now;

	if (pthread_mutex_lock(&sim->mutex) != 0)
		return (-1);
	now = get_time_ms();
	if (now == -1 || sim->finish)
	{
		pthread_mutex_unlock(&sim->mutex);
		return (-1);
	}
	best = find_eligible_request(sim, now);
	if (best == -1)
	{
		pthread_mutex_unlock(&sim->mutex);
		return (0);
	}
	complete_grant(sim, best, result, now);
	pthread_mutex_unlock(&sim->mutex);
	return (1);
}
