/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nide-wil <nide-wil@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 15:32:49 by nide-wil          #+#    #+#             */
/*   Updated: 2026/12/18 15:32:49 by nide-wil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void log_state(t_sim *sim, int coder_id, const char *state)
{
	pthread_mutex_lock(&sim->log_mutex);
	printf("%ld %d %s\n", now_ms() - sim->cfg.start_ms, coder_id, state); // im not sure i understand why we do now_ms() - start_ms
	pthread_mutex_unlock(&sim->log_mutex);
}
