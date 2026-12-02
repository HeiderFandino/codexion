/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelona.co> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 18:01:44 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/02 12:39:57 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_simulation	sim;

	if (argc != 9)
	{
		printf("Error: expected 8 arguments\n");
		return (1);
	}
	if (arguments_valid(argv))
		return (1);
	init_config(argv, &sim);
	if (scheduler_valid(argv, &sim.scheduler))
		return (1);
	if (init_simulation(&sim))
	{
		printf("Error: simulation initialization failed\n");
		return (1);
	}
	if (create_coder_threads(&sim))
	{
		printf("Error: coder thread failed\n");
		destroy_simulation(&sim);
		return (1);
	}
	destroy_simulation(&sim);
	return (0);
}
