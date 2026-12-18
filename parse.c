/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nide-wil <nide-wil@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 13:13:39 by nide-wil          #+#    #+#             */
/*   Updated: 2026/12/18 13:13:39 by nide-wil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

static int	parse_nonnegative(const char *str, int *out)
{
	long	value;
	int		i;
	int		digit;

	if (!str || !out || !str[0])
		return (1);
	value = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (1);
		digit = str[i] - '0';
		if (value > (INT_MAX - digit) / 10)
			return (1);
		value = value * 10 + digit;
		i++;
	}
	*out = (int)value;
	return (0);
}

static int	parse_scheduler(const char *str, t_scheduler *scheduler)
{
	if (!str || !scheduler)
		return (1);
	if (strcmp(str, "fifo") == 0)
	{
		*scheduler = FIFO;
		return (0);
	}
	else if (strcmp(str, "edf") == 0)
	{
		*scheduler = EDF;
		return (0);
	}
	return (1);
}

static int	parse_numeric_args(char **av, t_config *cfg)
{
	if (parse_nonnegative(av[1], &cfg->number_of_coders))
		return (1);
	if (parse_nonnegative(av[2], &cfg->time_to_burnout))
		return (1);
	if (parse_nonnegative(av[3], &cfg->time_to_compile))
		return (1);
	if (parse_nonnegative(av[4], &cfg->time_to_debug))
		return (1);
	if (parse_nonnegative(av[5], &cfg->time_to_refactor))
		return (1);
	if (parse_nonnegative(av[6], &cfg->number_of_compiles_required))
		return (1);
	if (parse_nonnegative(av[7], &cfg->dongle_cooldown))
		return (1);
	return (0);
}

static void	print_usage(void)
{
	fprintf(stderr, "Usage: ./codexion <number_of_coders> <time_to_burnout>\n");
	fprintf(stderr, " <time_to_compile> <time_to_debug> <time_to_refactor>\n");
	fprintf(stderr, " <number_of_compiles_required>\n");
	fprintf(stderr, " <dongle_cooldown> <scheduler>\n");
}

int	parse_args(int ac, char **av, t_config *cfg)
{
	if (!cfg)
		return (1);
	if (ac != 9)
	{
		print_usage();
		return (1);
	}
	if (parse_numeric_args(av, cfg))
	{
		fprintf(stderr, "Error: invalid numeric argument\n");
		return (1);
	}
	if (parse_scheduler(av[8], &cfg->scheduler))
	{
		fprintf(stderr, "Error: invalid scheduler\n");
		return (1);
	}
	return (0);
}
