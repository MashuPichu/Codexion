/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Coders.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: klucchin <klucchin@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 18:13:25 by klucchin          #+#    #+#             */
/*   Updated: 2026/07/28 17:27:18 by klucchin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Codexion.h"
 
int	sim_is_stopped(t_sim *sim)
{
	int	stopped;
 
	pthread_mutex_lock(&sim->state_lock);
	stopped = sim->stop_flag;
	pthread_mutex_unlock(&sim->state_lock);
	return (stopped);
}

void	sim_stop(t_sim *sim, int burned_out_id)
{
	int	already_stopped;
	int	i;
 
	pthread_mutex_lock(&sim->state_lock);
	already_stopped = sim->stop_flag;
	sim->stop_flag = 1;
	pthread_mutex_unlock(&sim->state_lock);
	if (already_stopped)
		return ;
	if (burned_out_id > 0)
		log_state(sim, burned_out_id, "burned out");
	i = 0;
	while (i < sim->config.number_of_coders)
	{
		pthread_mutex_lock(&sim->dongles[i].lock);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].lock);
		i++;
	}
}

static void	update_activity_start(t_coder *c)
{
	pthread_mutex_lock(&c->activity_lock);
	c->last_activity_start = get_timestamp_ms();
	pthread_mutex_unlock(&c->activity_lock);
}

static void	mark_compile_done(t_coder *c)
{
	int	all_done;
	int	i;
 
	pthread_mutex_lock(&c->sim->state_lock);
	c->compiles_done++;
	all_done = 1;
	i = 0;
	while (i < c->sim->config.number_of_coders)
	{
		if (c->sim->coders[i].compiles_done
			< c->sim->config.number_of_compiles_required)
			all_done = 0;
		i++;
	}
	pthread_mutex_unlock(&c->sim->state_lock);
	if (all_done)
		sim_stop(c->sim, 0);
}
 
void	*coder_routine(void *arg)
{
	t_coder	*c;
 
	c = (t_coder *)arg;
	while (!sim_is_stopped(c->sim))
	{
		if (!dongle_acquire_pair(c))
			break ;
		update_activity_start(c);
		log_state(c->sim, c->id, "is compiling");
		precise_sleep_ms(c->sim->config.time_to_compile);
		dongle_release_pair(c);
		mark_compile_done(c);
		if (sim_is_stopped(c->sim))
			break ;
		log_state(c->sim, c->id, "is debugging");
		precise_sleep_ms(c->sim->config.time_to_debug);
		if (sim_is_stopped(c->sim))
			break ;
		log_state(c->sim, c->id, "is refactoring");
		precise_sleep_ms(c->sim->config.time_to_refactor);
	}
	return (NULL);
}
