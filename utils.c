/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nide-wil <nide-wil@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 13:44:50 by nide-wil          #+#    #+#             */
/*   Updated: 2026/12/18 13:44:50 by nide-wil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "codexion.h"
#include <sys/time.h>

long now_ms(void)
{
	struct timeval tv;
	
	if (gettimeofday(&tv, NULL) != 0)
		return (-1);
	return ((tv.tv_sec * 1000L) + (tv.tv_usec / 1000L));
}

void sleep_ms(long ms)
{
	long	deadline;
	long	remaining;

	if (ms <= 0)
		return ;
	deadline = now_ms() + ms;
	while (1)
	{
		remaining = deadline - now_ms();
		if (remaining <= 0)
			break ;
		if (remaining > 5)
			usleep(500);
		else
			usleep(100);
	}
}
