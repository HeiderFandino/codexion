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

static int	unlock_result(t_simulation *sim, int result)
{
	pthread_mutex_unlock(&sim->mutex);
	return (result);
}

static int	complete_grant(t_simulation *sim, int best,
		t_request *result, long long now)
{
	int	coder_index;
	int	status;

	coder_index = sim->heap.requests[best].coder->id_coder - 1;
	status = reserve_dongles_locked(sim, coder_index, now);
	if (status != 1)
		return (status);
	heap_remove_at(&sim->heap, best, result, sim->scheduler);
	result->coder->granted = 1;
	log_event_locked(sim, result->coder->id_coder,
		"has taken a dongle", now);
	log_event_locked(sim, result->coder->id_coder,
		"has taken a dongle", now);
	pthread_cond_broadcast(&sim->cond);
	return (1);
}

int	grant_pending_request(t_simulation *sim, t_request *result)
{
	int			best;
	int			status;
	long long	now;

	if (pthread_mutex_lock(&sim->mutex) != 0)
		return (-1);
	now = get_time_ms();
	if (now == -1 || sim->finish)
		return (unlock_result(sim, -1));
	best = find_eligible_request(sim, now);
	if (best == -2)
		return (unlock_result(sim, -1));
	if (best == -1)
		return (unlock_result(sim, 0));
	status = complete_grant(sim, best, result, now);
	return (unlock_result(sim, status));
}
