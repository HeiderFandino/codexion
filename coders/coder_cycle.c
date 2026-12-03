/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_cycle.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:42:15 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/03 15:42:17 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <unistd.h>

static void	abort_compilation_start(t_coder *coder, long long now)
{
	t_simulation	*sim;

	sim = coder->sim;
	sim->finish = 1;
	release_dongles_locked(sim, coder->id_coder - 1, now);
	pthread_cond_broadcast(&sim->cond);
	pthread_mutex_unlock(&sim->mutex);
}

int	start_compilation(t_coder *coder)
{
	t_simulation	*sim;
	long long		now;

	sim = coder->sim;
	if (!wait_for_dongles(coder))
		return (0);
	if (pthread_mutex_lock(&sim->mutex) != 0)
		return (0);
	now = get_time_ms();
	if (now == -1 || sim->finish)
	{
		abort_compilation_start(coder, now);
		return (0);
	}
	coder->compile_start = now;
	log_event_locked(sim, coder->id_coder, "is compiling", now);
	pthread_mutex_unlock(&sim->mutex);
	return (1);
}

int	wait_phase(t_simulation *sim, int duration)
{
	long long	start;
	long long	now;

	start = get_time_ms();
	if (start == -1)
		return (stop_simulation(sim), 0);
	while (!simulation_finished(sim))
	{
		now = get_time_ms();
		if (now == -1)
			return (stop_simulation(sim), 0);
		if (now - start >= duration)
			return (1);
		usleep(1000);
	}
	return (0);
}

int	finish_compilation(t_coder *coder, int completed)
{
	t_simulation	*sim;
	long long		now;
	int				success;

	sim = coder->sim;
	if (pthread_mutex_lock(&sim->mutex) != 0)
		return (0);
	now = get_time_ms();
	if (now == -1)
		sim->finish = 1;
	success = (completed && !sim->finish);
	release_dongles_locked(sim, coder->id_coder - 1, now);
	if (success)
		coder->times_compiled++;
	pthread_cond_broadcast(&sim->cond);
	pthread_mutex_unlock(&sim->mutex);
	return (success);
}

int	coder_cycle(t_coder *coder)
{
	t_simulation	*sim;
	int				completed;

	sim = coder->sim;
	if (!start_compilation(coder))
		return (0);
	completed = wait_phase(sim, sim->time_to_compile);
	if (!finish_compilation(coder, completed))
		return (0);
	if (coder->times_compiled >= sim->compiles_required)
		return (0);
	if (!log_event(coder, "is debugging"))
		return (0);
	if (!wait_phase(sim, sim->time_to_debug))
		return (0);
	if (!log_event(coder, "is refactoring"))
		return (0);
	if (!wait_phase(sim, sim->time_to_refactor))
		return (0);
	return (1);
}
