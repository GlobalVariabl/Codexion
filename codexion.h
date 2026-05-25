/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: magram <magram@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 15:40:41 by magram            #+#    #+#             */
/*   Updated: 2026/05/17 04:27:24 by magram           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>
# include <time.h>

typedef struct s_data	t_data;

typedef struct s_waiter
{
	int			coder_id;
	long long	arrival;
	long long	deadline;
}	t_waiter;

typedef struct s_pqueue
{
	int			size;
	long long	capacity;
	int			use_edf;
	t_waiter	*heap;
}	t_pqueue;

typedef struct s_dongle
{
	int				in_use;
	long long		available_time;
	t_pqueue		queue;
	pthread_mutex_t	dongle_mutex;
	pthread_cond_t	cond;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	long long		last_compile;
	int				compile_count;
	int				left_id;
	int				right_id;
	t_data			*data;
	pthread_t		thread;
	pthread_mutex_t	code_mutex;
}	t_coder;

typedef struct s_data
{
	int				num_coders;
	long long		time_to_burnout;
	long long		time_to_compile;
	long long		time_to_debug;
	long long		time_to_refactor;
	int				compiles_required;
	long long		dongle_cooldown;
	int				use_edf;
	t_coder			*coders;
	t_dongle		*dongles;
	int				stop;
	long long		start_time;
	pthread_t		monitor;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	stop_mutex;
}	t_data;

long long	get_time(void);
void		log_state(t_data *data, int id, char *str);
int			init_sim(t_data *data);
int			init_coders(t_data *data);
int			init_dongles(t_data *data);
int			run_simulation(t_data *data);
void		cleanup_simulation(t_data *data);
int			pq_init(t_pqueue *pq, int capacity, int use_edf);
void		pq_free(t_pqueue *pq);
void		pq_push(t_pqueue *pq, int coder_id,
				long long arrival, long long deadline);
t_waiter	*pq_top(t_pqueue *pq);
void		pq_pop(t_pqueue *pq);
void		pq_swap(t_waiter *a, t_waiter *b);
long long	pq_key(t_waiter *w, int use_edf);
void		pq_remove(t_pqueue *pq, int coder_id);
int			pq_compare(t_waiter *a, t_waiter *b, int use_edf);
int			take_dongle(t_data *data, int dongle_id,
				int coder_id, long long deadline);
void		release_dongle(t_dongle *dongle, t_data *data);
void		*coder_routine(void *arg);
void		*monitor_routine(void *arg);
int			is_stop(t_data *data);
void		acquire_both(t_coder *code, int *first, int *second);

#endif