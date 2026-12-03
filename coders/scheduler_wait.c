/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler_wait.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:02:28 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/03 15:02:32 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <errno.h>

static int	queue_coder(t_coder *coder)
{
	t_simulation	*sim;
	t_request		request;

	sim = coder->sim;
	if (pthread_mutex_lock(&sim->mutex) != 0)
		return (0);
	if (sim->finish)
		return (pthread_mutex_unlock(&sim->mutex), 0);
	request.arrival_time = get_time_ms();
	if (request.arrival_time == -1)
		return (queue_error(sim));
	request.coder = coder;
	request.sequence = sim->next_sequence++;
	request.deadline = coder->compile_start + sim->time_to_burnout;
	if (heap_push(&sim->heap, request, sim->scheduler) != 0)
		return (queue_error(sim));
	pthread_mutex_unlock(&sim->mutex);
	return (1);
}

static int	dispatch_grants(t_simulation *sim)
{
	t_request	request;
	int			status;

	while (1)
	{
		status = grant_pending_request(sim, &request);
		if (status <= 0)
			return (status);
	}
}

static int	wait_one_tick(t_simulation *sim)
{
	struct timeval	tv;
	struct timespec	until;
	int				result;

	if (gettimeofday(&tv, NULL) != 0)
		return (1);
	until.tv_sec = tv.tv_sec;
	until.tv_nsec = tv.tv_usec * 1000 + 1000000;
	if (until.tv_nsec >= 1000000000)
	{
		until.tv_sec++;
		until.tv_nsec -= 1000000000;
	}
	result = pthread_cond_timedwait(&sim->cond, &sim->mutex, &until);
	if (result != 0 && result != ETIMEDOUT)
		return (1);
	return (0);
}

static int	check_grant(t_coder *coder)
{
	t_simulation	*sim;
	int				granted;

	sim = coder->sim;
	if (pthread_mutex_lock(&sim->mutex) != 0)
		return (-1);
	if (coder->granted || sim->finish)
	{
		granted = (coder->granted && !sim->finish);
		coder->granted = 0;
		pthread_mutex_unlock(&sim->mutex);
		return (granted * 2 - 1);
	}
	if (wait_one_tick(sim))
	{
		pthread_mutex_unlock(&sim->mutex);
		return (-1);
	}
	pthread_mutex_unlock(&sim->mutex);
	return (0);
}

int	wait_for_dongles(t_coder *coder)
{
	int	status;

	if (!queue_coder(coder))
		return (0);
	while (1)
	{
		if (dispatch_grants(coder->sim) < 0)
			return (0);
		status = check_grant(coder);
		if (status != 0)
			return (status == 1);
	}
}
