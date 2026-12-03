/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles_release.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 17:17:00 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/03 17:17:02 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	mark_released(t_dongle *dongle, long long now)
{
	dongle->in_use = 0;
	if (now != -1)
		dongle->last_release_ms = now;
}

static int	release_pair(t_simulation *sim, int first, int second,
		long long now)
{
	int	unlock_first;
	int	unlock_second;

	if (pthread_mutex_lock(&sim->dongles[first].mutex) != 0)
		return (-1);
	if (first != second)
	{
		if (pthread_mutex_lock(&sim->dongles[second].mutex) != 0)
			return (pthread_mutex_unlock(&sim->dongles[first].mutex), -1);
	}
	mark_released(&sim->dongles[first], now);
	if (first != second)
		mark_released(&sim->dongles[second], now);
	unlock_second = 0;
	if (first != second)
		unlock_second = pthread_mutex_unlock(&sim->dongles[second].mutex);
	unlock_first = pthread_mutex_unlock(&sim->dongles[first].mutex);
	if (unlock_first != 0 || unlock_second != 0)
		return (-1);
	return (0);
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
	if (release_pair(sim, first, second, now) != 0)
	{
		sim->finish = 1;
		pthread_cond_broadcast(&sim->cond);
	}
}
