/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nide-wil <nide-wil@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 14:53:48 by nide-wil          #+#    #+#             */
/*   Updated: 2026/12/18 15:51:18 by nide-wil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void fake_acquire(t_coder *coder)
{
	log_state(coder->sim, coder->id, "has taken a dongle");
	log_state(coder->sim, coder->id, "has taken a dongle");
}

void *coder_routine(void *arg)
{
	t_coder *coder = (t_coder *)arg;
	while (coder->compiles_done < coder->sim->cfg.number_of_compiles_required)
	{
		fake_acquire(coder);
		log_state(coder->sim, coder->id, "is compiling");
		sleep_ms(coder->sim->cfg.time_to_compile);
		coder->compiles_done++;
		log_state(coder->sim, coder->id, "is debugging");
		sleep_ms(coder->sim->cfg.time_to_debug);
		log_state(coder->sim, coder->id, "is refactoring");
		sleep_ms(coder->sim->cfg.time_to_refactor);
	}
	return (NULL);
}
