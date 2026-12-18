/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nide-wil <nide-wil@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:57:03 by nide-wil          #+#    #+#             */
/*   Updated: 2026/12/18 17:52:28 by nide-wil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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

void cleanup(t_coder *coders, pthread_t *threads)
{
	free(coders);
	free(threads);
}

int	main(int ac, char **av)
{
	t_sim		sim;
	t_coder		*coders;
	pthread_t	*threads;
	int			created;
	int			join_failed;
	int			i;

	memset(&sim, 0, sizeof(sim));
	if (parse_args(ac, av, &sim.cfg))
		return (1);
	if (!isvalid_config(&sim.cfg))
	{
		fprintf(stderr, "Error: config is invalid.\n");
		return (1);
	}
	pthread_mutex_init(&sim.log_mutex, NULL);
	created = 0;

	coders = malloc(sizeof(t_coder) * sim.cfg.number_of_coders);
	if (!coders)
		return (1);
	threads = malloc(sizeof(pthread_t) * sim.cfg.number_of_coders);
	if (!threads)
	{
		free(coders);
		pthread_mutex_destroy(&sim.log_mutex);
		return (1);
	}

	i = 0;
	while (i < sim.cfg.number_of_coders)
	{
		coders[i].compiles_done = 0;
		coders[i].sim = &sim;
		coders[i].id = i + 1;
		i++;
	}
	sim.cfg.start_ms = now_ms();
	i = 0;
	while (i < sim.cfg.number_of_coders)
	{
		if (pthread_create(&threads[i], NULL, coder_routine, &coders[i]) != 0)
			break;
		i++;
		created++;
	}
	i = 0;
	join_failed = 0;
	while (i < created)
	{
		if (pthread_join(threads[i], NULL) != 0)
		{	
			join_failed = 1;
			fprintf(stderr, "Error: failed to join thread %d", i + 1);
		}
		i++;
	}
	if (join_failed)
	{
		// cleanup(coders, threads);
		return (1);
	}
	pthread_mutex_destroy(&sim.log_mutex);
	cleanup(coders, threads);
	if (created < sim.cfg.number_of_coders)
		return (1);
	return (0);
}
