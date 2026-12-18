/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nide-wil <nide-wil@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 14:53:48 by nide-wil          #+#    #+#             */
/*   Updated: 2026/12/18 15:13:50 by nide-wil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void fake_acquire(t_coder coder)
{
	printf("coder %d takes left usb\n", coder.id);
	printf("coder %d takes right usb\n", coder.id);
}

void *coder_routine(void *arg)
{
	t_coder *coder = (t_coder *)arg;
	printf("START: coder %d\n", coder->id);
	while (coder->compiles_done < coder->sim->cfg.number_of_compiles_required)
	{
		fake_acquire(*coder);
		printf("[%d] Compiling...\n", coder->id);
		sleep_ms(coder->sim->cfg.time_to_compile);
		printf("[%d] Debugging...\n", coder->id);
		sleep_ms(coder->sim->cfg.time_to_debug);
		printf("[%d] Refactoring...\n", coder->id);
		sleep_ms(coder->sim->cfg.time_to_refactor);
		coder->compiles_done++;
	}
	return (NULL);
}
