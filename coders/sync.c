/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sync.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:59:12 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/03 14:59:14 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_sync(t_simulation *sim)
{
	if (pthread_mutex_init(&sim->mutex, NULL) != 0)
		return (1);
	if (pthread_cond_init(&sim->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->mutex);
		return (1);
	}
	return (0);
}
