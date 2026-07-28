/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: klucchin <klucchin@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/02 20:02:18 by klucchin          #+#    #+#             */
/*   Updated: 2026/07/28 17:26:46 by klucchin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Codexion.h"

int	sim_init(t_sim *sim, t_config *cfg)
{
	int	n;
	int	i;

	n = cfg->number_of_coders;
	sim->config = *cfg;
	sim->coders = malloc(sizeof(t_coder) * n);
	sim->dongles = malloc(sizeof(t_dongle) * n);
	if (sim->coders == NULL || sim->dongles == NULL)
		return (0);
	pthread_mutex_init(&sim->log_lock, NULL);
	pthread_mutex_init(&sim->state_lock, NULL);
	sim->stop_flag = 0;
	sim->start_time = get_timestamp_ms();
	i = 0;
	while (i < n)
	{
		dongle_init(&sim->dongles[i], i, sim);
		i++;
	}
	i = 0;
	while (i < n)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].compiles_done = 0;
		sim->coders[i].last_activity_start = sim->start_time;
		pthread_mutex_init(&sim->coders[i].activity_lock, NULL);
		sim->coders[i].sim = sim;
		sim->coders[i].right = &sim->dongles[i];
		sim->coders[i].left = &sim->dongles[(i - 1 + n) % n];
		i++;
	}
	return (1);
}

void	sim_destroy(t_sim *sim)
{
	int	i;
	int	n;

	n = sim->config.number_of_coders;
	i = 0;
	while (i < n)
	{
		dongle_destroy(&sim->dongles[i]);
		pthread_mutex_destroy(&sim->coders[i].activity_lock);
		i++;
	}
	pthread_mutex_destroy(&sim->log_lock);
	pthread_mutex_destroy(&sim->state_lock);
	free(sim->coders);
	free(sim->dongles);
}

int	sim_run(t_sim *sim)
{
	int	i;
	int	created;

	created = 0;
	if (pthread_create(&sim->monitor, NULL, monitor_routine, sim) != 0)
		return (0);
	i = 0;
	while (i < sim->config.number_of_coders)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_routine, &sim->coders[i]) != 0)
		{
			sim_stop(sim, 0);
			break ;
		}
		created++;
		i++;
	}
	i = 0;
	while (i < created)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
	pthread_join(sim->monitor, NULL);
	return (1);
}