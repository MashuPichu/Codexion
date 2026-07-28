/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: klucchin <klucchin@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/12 15:14:00 by klucchin          #+#    #+#             */
/*   Updated: 2026/07/28 17:26:40 by klucchin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Codexion.h"

# define MONITOR_TICK_MS 2

static long long	coder_deadline(t_coder *c)
{
	long long	deadline;

	pthread_mutex_lock(&c->activity_lock);
	deadline = c->last_activity_start + c->sim->config.time_to_burnout;
	pthread_mutex_unlock(&c->activity_lock);
	return (deadline);
}

static int	sweep_for_burnout(t_sim *sim)
{
	int			i;
	long long	now;

	now = get_timestamp_ms();
	i = 0;
	while (i < sim->config.number_of_coders)
	{
		if (now >= coder_deadline(&sim->coders[i]))
			return (sim->coders[i].id);
		i++;
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;
	int		burned_out_id;

	sim = (t_sim *)arg;
	while (!sim_is_stopped(sim))
	{
		burned_out_id = sweep_for_burnout(sim);
		if (burned_out_id != 0)
		{
			sim_stop(sim, burned_out_id);
			break ;
		}
		usleep(MONITOR_TICK_MS * 1000);
	}
	return (NULL);
}
