/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: klucchin <klucchin@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/28 15:15:35 by klucchin          #+#    #+#             */
/*   Updated: 2026/07/28 17:26:19 by klucchin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Codexion.h"

long long	get_timestamp_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((long long)tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	precise_sleep_ms(long long ms)
{
	long long	start;
	long long	remaining;

	start = get_timestamp_ms();
	remaining = ms;
	while (remaining > 0)
	{
		if (remaining > 1)
			usleep(1000);
		else
			usleep(remaining * 1000);
		remaining = ms - (get_timestamp_ms() - start);
	}
}