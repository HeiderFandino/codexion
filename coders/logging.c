/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logging.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:57:20 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/03 15:57:22 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <unistd.h>

static int	append_number(char *dst, long long number)
{
	char	tmp[24];
	int		i;
	int		j;

	i = 0;
	j = 0;
	if (number < 0)
	{
		dst[j++] = '-';
		number = -number;
	}
	while (number >= 10)
	{
		tmp[i++] = '0' + number % 10;
		number /= 10;
	}
	tmp[i++] = '0' + number;
	while (i > 0)
		dst[j++] = tmp[--i];
	return (j);
}

static int	append_text(char *dst, const char *src)
{
	int	i;

	i = 0;
	while (src[i])
	{
		dst[i] = src[i];
		i++;
	}
	return (i);
}

int	log_event_locked(t_simulation *sim, int id,
		const char *message, long long now)
{
	char	line[128];
	int		i;

	i = append_number(line, now - sim->start_time);
	line[i++] = ' ';
	i += append_number(line + i, id);
	line[i++] = ' ';
	i += append_text(line + i, message);
	line[i++] = '\n';
	return (write(1, line, i) == i);
}

int	log_event(t_coder *coder, const char *message)
{
	t_simulation	*sim;
	long long		now;
	int				result;

	sim = coder->sim;
	if (pthread_mutex_lock(&sim->mutex) != 0)
		return (0);
	result = 0;
	if (!sim->finish)
	{
		now = get_time_ms();
		if (now != -1)
			result = log_event_locked(sim, coder->id_coder,
					message, now);
	}
	pthread_mutex_unlock(&sim->mutex);
	return (result);
}
