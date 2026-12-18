/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nide-wil <nide-wil@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 11:00:50 by nide-wil          #+#    #+#             */
/*   Updated: 2026/12/18 13:13:39 by nide-wil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>

typedef enum e_scheduler
{
	FIFO,
	EDF,
}	t_scheduler;

typedef struct s_config
{
	int				number_of_coders;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				number_of_compiles_required;
	int				dongle_cooldown;
	t_scheduler		scheduler;
	long			start_ms;
}	t_config;

typedef struct s_sim
{
	t_config		cfg;
	pthread_mutex_t	log_mutex;
}	t_sim;

typedef struct s_coder
{
	int				id;
	t_sim			*sim;
	int				compiles_done;
}	t_coder;

int	parse_args(int ac, char **av, t_config *cfg);
int	isvalid_config(t_config *cfg);
long now_ms(void);
void sleep_ms(long ms);
void *coder_routine(void *arg);
void log_state(t_sim *sim, int coder_id, const char *state);

#endif
