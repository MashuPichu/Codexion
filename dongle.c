/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: klucchin <klucchin@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/28 15:13:09 by klucchin          #+#    #+#             */
/*   Updated: 2026/07/28 17:27:02 by klucchin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Codexion.h"

void	dongle_init(t_dongle *d, int id, t_sim *sim)
{
	d->id = id;
	pthread_mutex_init(&d->lock, NULL);
	pthread_cond_init(&d->cond, NULL);
	d->available = 1;
	d->available_at = get_timestamp_ms();
	heap_init(&d->waiters, 2);
	d->sim = sim;
}

void	dongle_destroy(t_dongle *d)
{
	pthread_mutex_destroy(&d->lock);
	pthread_cond_destroy(&d->cond);
	heap_destroy(&d->waiters);
}

static long long	compute_priority(t_coder *c)
{
	long long	prio;

	if (c->sim->config.scheduler == SCHED_FIFO_MODE)
		return (get_timestamp_ms());
	pthread_mutex_lock(&c->activity_lock);
	prio = c->last_activity_start + c->sim->config.time_to_burnout;
	pthread_mutex_unlock(&c->activity_lock);
	return (prio);
}

static void	ms_to_timespec(long long ms, struct timespec *ts)
{
	ts->tv_sec = ms / 1000;
	ts->tv_nsec = (ms % 1000) * 1000000;
}

static int	dongle_acquire_single(t_dongle *d, t_coder *c)
{
	t_request		req;
	struct timespec	abstime;
	int				ready;

	pthread_mutex_lock(&d->lock);
	req.coder_id = c->id;
	req.priority = compute_priority(c);
	heap_push(&d->waiters, req);
	ready = (d->available && get_timestamp_ms() >= d->available_at
			&& heap_peek(&d->waiters).coder_id == c->id);
	while (!ready)
	{
		if (sim_is_stopped(c->sim))
		{
			heap_remove(&d->waiters, c->id);
			pthread_mutex_unlock(&d->lock);
			return (0);
		}
		ms_to_timespec(d->available_at, &abstime);
		pthread_cond_timedwait(&d->cond, &d->lock, &abstime);
		ready = (d->available && get_timestamp_ms() >= d->available_at
				&& heap_peek(&d->waiters).coder_id == c->id);
	}
	heap_pop(&d->waiters);
	d->available = 0;
	pthread_mutex_unlock(&d->lock);
	log_state(c->sim, c->id, "has taken a dongle");
	return (1);
}

static void	dongle_release_single(t_dongle *d, t_coder *c)
{
	(void)c;
	pthread_mutex_lock(&d->lock);
	d->available = 1;
	d->available_at = get_timestamp_ms() + d->sim->config.dongle_cooldown;
	pthread_cond_broadcast(&d->cond);
	pthread_mutex_unlock(&d->lock);
}

int	dongle_acquire_pair(t_coder *c)
{
	t_dongle	*first;
	t_dongle	*second;

	if (c->left->id < c->right->id)
	{
		first = c->left;
		second = c->right;
	}
	else
	{
		first = c->right;
		second = c->left;
	}
	if (!dongle_acquire_single(first, c))
		return (0);
	if (!dongle_acquire_single(second, c))
	{
		dongle_release_single(first, c);
		return (0);
	}
	return (1);
}

void	dongle_release_pair(t_coder *c)
{
	dongle_release_single(c->left, c);
	dongle_release_single(c->right, c);
}