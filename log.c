/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: klucchin <klucchin@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/28 15:15:13 by klucchin          #+#    #+#             */
/*   Updated: 2026/07/28 17:24:59 by klucchin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Codexion.h"


void	log_state(t_sim *sim, int coder_id, const char *msg)
{
	long long	elapsed;

	pthread_mutex_lock(&sim->log_lock);
	elapsed = get_timestamp_ms() - sim->start_time;
	printf("%lld %d %s\n", elapsed, coder_id, msg);
	fflush(stdout);
	pthread_mutex_unlock(&sim->log_lock);
}