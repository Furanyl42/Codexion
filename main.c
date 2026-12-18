/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nide-wil <nide-wil@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:57:03 by nide-wil          #+#    #+#             */
/*   Updated: 2026/12/18 13:13:39 by nide-wil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <pthread.h>
#include <stdio.h>
#include <string.h>

static int	has_valid_times(t_config *cfg)
{
	if (cfg->time_to_burnout <= 0)
		return (0);
	if (cfg->time_to_compile < 0)
		return (0);
	if (cfg->time_to_debug < 0)
		return (0);
	if (cfg->time_to_refactor < 0)
		return (0);
	if (cfg->dongle_cooldown < 0)
		return (0);
	return (1);
}

int	isvalid_config(t_config *cfg)
{
	if (!cfg)
		return (0);
	if (cfg->number_of_coders < 1)
		return (0);
	if (cfg->number_of_compiles_required < 1)
		return (0);
	if (cfg->scheduler != FIFO && cfg->scheduler != EDF)
		return (0);
	return (has_valid_times(cfg));
}

int	main(int ac, char **av)
{
	t_sim		sim;
	t_coder		coder;
	pthread_t	thread;

	memset(&sim, 0, sizeof(sim));
	if (parse_args(ac, av, &sim.cfg))
		return (1);
	if (!isvalid_config(&sim.cfg))
	{
		fprintf(stderr, "Error: config is invalid.\n");
		return (1);
	}
	sim.cfg.start_ms = now_ms();
	pthread_mutex_init(&sim.log_mutex, NULL);
	coder.id = 1;
	coder.sim = &sim;
	coder.compiles_done = 0;
	if (pthread_create(&thread, NULL, coder_routine, &coder) != 0)
		return (1);
	if (pthread_join(thread, NULL) != 0)
		return (1);
	pthread_mutex_destroy(&sim.log_mutex);
	return (0);
}
