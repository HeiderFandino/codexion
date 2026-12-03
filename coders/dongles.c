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

	pthread_mutex_lock(&sim->dongles[index].mutex);
	available = available_locked(sim, index, now);
	pthread_mutex_unlock(&sim->dongles[index].mutex);
	return (available);
}

int	reserve_dongles_locked(t_simulation *sim, int i, long long now)
{
	int	first;
	int	second;
	int	available;

	first = i;
	second = (i + 1) % sim->number_of_coders;
	if (first == second)
		return (0);
	if (first > second)
	{
		first = second;
		second = i;
	}
	pthread_mutex_lock(&sim->dongles[first].mutex);
	pthread_mutex_lock(&sim->dongles[second].mutex);
	available = available_locked(sim, first, now)
		&& available_locked(sim, second, now);
	if (available)
	{
		sim->dongles[first].in_use = 1;
		sim->dongles[second].in_use = 1;
	}
	pthread_mutex_unlock(&sim->dongles[second].mutex);
	pthread_mutex_unlock(&sim->dongles[first].mutex);
	return (available);
}

static void	mark_released(t_dongle *dongle, long long now)
{
	dongle->in_use = 0;
	if (now != -1)
		dongle->last_release_ms = now;
}

void	release_dongles_locked(t_simulation *sim, int i, long long now)
{
	int	first;
	int	second;

	first = i;
	second = (i + 1) % sim->number_of_coders;
	if (first > second)
	{
		first = second;
		second = i;
	}
	pthread_mutex_lock(&sim->dongles[first].mutex);
	if (first != second)
		pthread_mutex_lock(&sim->dongles[second].mutex);
	mark_released(&sim->dongles[first], now);
	if (first != second)
		mark_released(&sim->dongles[second], now);
	if (first != second)
		pthread_mutex_unlock(&sim->dongles[second].mutex);
	pthread_mutex_unlock(&sim->dongles[first].mutex);
}
