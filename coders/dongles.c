/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:16:38 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/03 15:16:40 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	available_locked(t_simulation *sim, int index, long long now)
{
	t_dongle	*dongle;

	dongle = &sim->dongles[index];
	if (dongle->in_use)
		return (0);
	if (dongle->last_release_ms == 0)
		return (1);
	return (now - dongle->last_release_ms >= sim->dongle_cooldown);
}

int	dongle_available(t_simulation *sim, int index, long long now)
{
	int	available;

	if (pthread_mutex_lock(&sim->dongles[index].mutex) != 0)
		return (-1);
	available = available_locked(sim, index, now);
	if (pthread_mutex_unlock(&sim->dongles[index].mutex) != 0)
		return (-1);
	return (available);
}

static int	reserve_pair(t_simulation *sim, int first, int second,
		long long now)
{
	int	available;
	int	unlock_second;
	int	unlock_first;

	if (pthread_mutex_lock(&sim->dongles[first].mutex) != 0)
		return (-1);
	if (pthread_mutex_lock(&sim->dongles[second].mutex) != 0)
		return (pthread_mutex_unlock(&sim->dongles[first].mutex), -1);
	available = available_locked(sim, first, now)
		&& available_locked(sim, second, now);
	if (available)
	{
		sim->dongles[first].in_use = 1;
		sim->dongles[second].in_use = 1;
	}
	unlock_second = pthread_mutex_unlock(&sim->dongles[second].mutex);
	unlock_first = pthread_mutex_unlock(&sim->dongles[first].mutex);
	if (unlock_second != 0 || unlock_first != 0)
		return (-1);
	return (available);
}

int	reserve_dongles_locked(t_simulation *sim, int i, long long now)
{
	int	first;
	int	second;

	first = i;
	second = (i + 1) % sim->number_of_coders;
	if (first == second)
		return (0);
	if (first > second)
	{
		first = second;
		second = i;
	}
	return (reserve_pair(sim, first, second, now));
}
