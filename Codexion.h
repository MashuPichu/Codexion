/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: klucchin <klucchin@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 18:06:38 by klucchin          #+#    #+#             */
/*   Updated: 2026/07/28 15:18:36 by klucchin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
 
# include <pthread.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>
 
# define SCHED_FIFO_MODE 0
# define SCHED_EDF_MODE  1
 
typedef struct s_sim t_sim;
 

typedef struct s_request
{
	int		coder_id;
	long long	priority;
}	t_request;
 

typedef struct s_heap
{
	t_request	*data;
	int			size;
	int			capacity;
}	t_heap;
 
typedef struct s_dongle
{
	int				id;
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
	int				available;
	long long		available_at;
	t_heap			waiters;
	t_sim			*sim;
}	t_dongle;
 
typedef struct s_coder
{
	int				id;
	pthread_t		thread;
	t_dongle		*left;
	t_dongle		*right;
	int				compiles_done;
	long long		last_activity_start;
	pthread_mutex_t	activity_lock;
	t_sim			*sim;
}	t_coder;
 
typedef struct s_config
{
	int		number_of_coders;
	long long	time_to_burnout;
	long long	time_to_compile;
	long long	time_to_debug;
	long long	time_to_refactor;
	int		number_of_compiles_required;
	long long	dongle_cooldown;
	int		scheduler;
}	t_config;
 
struct s_sim
{
	t_config		config;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_t		monitor;
	pthread_mutex_t	log_lock;
	pthread_mutex_t	state_lock;
	int				stop_flag;
	long long		start_time;
};
 
/* time.c */
long long	get_timestamp_ms(void);
void		precise_sleep_ms(long long ms);
 
/* log.c */
void		log_state(t_sim *sim, int coder_id, const char *msg);
 
/* heap.c */
void		heap_init(t_heap *h, int capacity);
void		heap_destroy(t_heap *h);
void		heap_push(t_heap *h, t_request req);
t_request	heap_peek(t_heap *h);
void		heap_pop(t_heap *h);
int			heap_is_empty(t_heap *h);
int			heap_contains(t_heap *h, int coder_id);
void		heap_remove(t_heap *h, int coder_id);
 
/* dongle.c */
void		dongle_init(t_dongle *d, int id, t_sim *sim);
void		dongle_destroy(t_dongle *d);
int			dongle_acquire_pair(t_coder *c);
void		dongle_release_pair(t_coder *c);
 
/* coder.c */
void		*coder_routine(void *arg);
int			sim_is_stopped(t_sim *sim);
void		sim_stop(t_sim *sim, int coder_id_that_burned_out);
 
/* monitor.c */
void		*monitor_routine(void *arg);
 
/* parsing.c */
int			parse_args(int argc, char **argv, t_config *cfg);
 
/* init.c */
int			sim_init(t_sim *sim, t_config *cfg);
void		sim_destroy(t_sim *sim);
int			sim_run(t_sim *sim);
 
#endif
