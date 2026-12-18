/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nide-wil <nide-wil@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:57:03 by nide-wil          #+#    #+#             */
/*   Updated: 2026/12/18 10:50:31 by nide-wil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <complex.h>
#include <pthread.h>
#include <stdio.h>
#include "codexion.h"
#include <string.h>
#include <stdlib.h>

int isvalid_config(t_config *cfg)
{
	if (cfg->number_of_coders < 1 || cfg->number_of_compiles_required < 1 || cfg->time_to_burnout <= 0 || cfg->time_to_compile < 0 || cfg->time_to_debug < 0 || cfg->time_to_refactor < 0)
		return (0);
	return (1);
}
int parse_args(int ac, char **av, t_config *cfg)
{
	int arg_idx;
	int i;
	if (ac != 9)
	{
		printf("Usage: ./Codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>\n\n");
		return (1);	
	}
	arg_idx = 1;
	while (arg_idx < ac)
	{
		i = 0;
		while (av[arg_idx][i] && arg_idx < 8)
		{
			if (av[arg_idx][i] < '0' || av[arg_idx][i] > '9')
			{
				fprintf(stderr, "Error: invalid char");
				return (1);
			}
			i++;
		}
		if (arg_idx == 8)
		{
			if (strcmp(av[arg_idx], "fifo") == 0)
				cfg->scheduler = FIFO;
			else if (strcmp(av[arg_idx], "edf") == 0)
				cfg->scheduler = EDF;
			else {
				fprintf(stderr, "Error: invalid scheduler\n");
				return (1);
			}

		}
		if (i == 0 && arg_idx < 8)
		{
			fprintf(stderr, "Error at arg %d: empty string\n", arg_idx);
			return (1);
		}
		switch (arg_idx)
		{
			case 1:
				cfg->number_of_coders = atoi(av[arg_idx]);	
			case 2:
				cfg->time_to_burnout = atoi(av[arg_idx]);	
			case 3:
				cfg->time_to_compile = atoi(av[arg_idx]);	
			case 4:
				cfg->time_to_debug = atoi(av[arg_idx]);
			case 5:
				cfg->time_to_refactor = atoi(av[arg_idx]);
			case 6:
				cfg->number_of_compiles_required = atoi(av[arg_idx]);
			case 7:
				cfg->dongle_cooldown = atoi(av[arg_idx]);
		}
		arg_idx++;
	}
	return (0);
}
static const char *scheduler_name(t_scheduler scheduler)
{
	if (scheduler == FIFO)
		return ("FIFO");
	if (scheduler == EDF)
		return ("EDF");
	return ("UNKNOWN");
}

void print_config(const t_config *cfg)
{
	if (!cfg)
	{
		printf("config: (null)\n");
		return ;
	}
	printf("number_of_coders: %d\n", cfg->number_of_coders);
	printf("time_to_burnout: %d\n", cfg->time_to_burnout);
	printf("time_to_compile: %d\n", cfg->time_to_compile);
	printf("time_to_debug: %d\n", cfg->time_to_debug);
	printf("time_to_refactor: %d\n", cfg->time_to_refactor);
	printf("number_of_compiles_required: %d\n", cfg->number_of_compiles_required);
	printf("dongle_cooldown: %d\n", cfg->dongle_cooldown);
	printf("scheduler: %s (%d)\n", scheduler_name(cfg->scheduler), cfg->scheduler);
	printf("start_ms: %ld\n", cfg->start_ms);
}

int main(int ac, char **av)
{
	t_config cfg;
	if (parse_args(ac, av, &cfg) == 1)
		return (1);
	if (!isvalid_config(&cfg))
	{
		fprintf(stderr, "Error: config is invalid.\n");
		return (1);
	}
	print_config(&cfg);
	return (0);
}
