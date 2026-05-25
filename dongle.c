/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: magram <magram@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 05:33:43 by magram            #+#    #+#             */
/*   Updated: 2026/05/18 19:04:49 by magram           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	is_stop(t_data *data)
{
	int	stop_flag;

	stop_flag = 0;
	pthread_mutex_lock(&data->stop_mutex);
	stop_flag = data->stop;
	pthread_mutex_unlock(&data->stop_mutex);
	return (stop_flag);
}

static void	setup_timespec(struct timespec *ts, long long wait_time_ms)
{
	struct timeval	tv;
	long long		wait_ns;

	gettimeofday(&tv, NULL);
	ts->tv_sec = tv.tv_sec;
	ts->tv_nsec = tv.tv_usec * 1000;
	wait_ns = wait_time_ms * 1000000L;
	ts->tv_nsec += wait_ns;
	if (ts->tv_nsec >= 1000000000L)
	{
		ts->tv_sec += ts->tv_nsec / 1000000000L;
		ts->tv_nsec = ts->tv_nsec % 1000000000L;
	}
}

static int	try_acquire(t_dongle *dongl, t_data *data, int coder_id)
{
	struct timespec	ts;
	t_waiter		*top;
	long long		now;

	now = get_time();
	top = pq_top(&dongl->queue);
	if (!dongl->in_use && now >= dongl->available_time
		&& top && top->coder_id == coder_id)
	{	
		dongl->in_use = 1;
		pq_pop(&dongl->queue);
		log_state(data, coder_id, "has taken a dongle");
		return (1);
	}
	if (dongl->available_time > now)
		setup_timespec(&ts, dongl->available_time - now);
	else
		setup_timespec(&ts, data->time_to_burnout);
	pthread_cond_timedwait(&dongl->cond, &dongl->dongle_mutex, &ts);
	return (0);
}

int	take_dongle(t_data *data, int dongle_id, int coder_id, long long deadline)
{
	t_dongle	*dongl;
	int			ret;

	dongl = &data->dongles[dongle_id];
	pthread_mutex_lock(&dongl->dongle_mutex);
	pq_push(&dongl->queue, coder_id, get_time(), deadline);
	ret = 0;
	while (1)
	{
		if (is_stop(data))
			break ;
		if (try_acquire(dongl, data, coder_id))
		{
			ret = 1;
			break ;
		}
	}
	if (!ret)
		pq_remove(&dongl->queue, coder_id);
	pthread_mutex_unlock(&dongl->dongle_mutex);
	return (ret);
}

void	release_dongle(t_dongle *dongle, t_data *data)
{
	pthread_mutex_lock(&dongle->dongle_mutex);
	dongle->available_time = get_time() + data->dongle_cooldown;
	dongle->in_use = 0;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->dongle_mutex);
}
