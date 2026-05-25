/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: magram <magram@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 15:43:38 by magram            #+#    #+#             */
/*   Updated: 2026/05/22 22:59:14 by magram           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_state(t_data *data, int id, char *str)
{
	long long	time;

	pthread_mutex_lock(&data->print_mutex);
	if (!is_stop(data))
	{
		time = get_time() - data->start_time;
		printf("%lld %d %s\n", time, id, str);
	}
	pthread_mutex_unlock(&data->print_mutex);
}

static void	stop_simulation(t_data *watch)
{
	int	j;

	j = 0;
	while (j < watch->num_coders)
	{
		pthread_mutex_lock(&watch->dongles[j].dongle_mutex);
		pthread_cond_broadcast(&watch->dongles[j].cond);
		pthread_mutex_unlock(&watch->dongles[j].dongle_mutex);
		j++;
	}
}

static int	check_burnout(t_data *watch, int i, long long now)
{
	long long	deadline;
	int			coder_id;

	coder_id = watch->coders[i].id;
	deadline = watch->coders[i].last_compile + watch->time_to_burnout;
	if (now >= deadline)
	{
		pthread_mutex_lock(&watch->stop_mutex);
		watch->stop = 1;
		pthread_mutex_unlock(&watch->stop_mutex);
		pthread_mutex_lock(&watch->print_mutex);
		printf("%lld %d burned out\n", get_time() - watch->start_time, coder_id);
		pthread_mutex_unlock(&watch->print_mutex);
		stop_simulation(watch);
		return (1);
	}
	return (0);
}

static int	scan_coders(t_data *watch, long long now, int *finished)
{
	int	i;

	i = 0;
	while (i < watch->num_coders)
	{
		pthread_mutex_lock(&watch->coders[i].code_mutex);
		if (watch->coders[i].compile_count < watch->compiles_required)
		{
			if (check_burnout(watch, i, now))
			{
				pthread_mutex_unlock(&watch->coders[i].code_mutex);
				return (1);
			}
			pthread_mutex_unlock(&watch->coders[i].code_mutex);
		}
		else
		{
			(*finished)++;
			pthread_mutex_unlock(&watch->coders[i].code_mutex);
		}
		i++;
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_data		*watch;
	int			finished;
	long long	now;

	watch = (t_data *)arg;
	while (1)
	{
		if (is_stop(watch))
			return (NULL);
		now = get_time();
		finished = 0;
		if (scan_coders(watch, now, &finished))
			return (NULL);
		if (finished == watch->num_coders)
		{
			pthread_mutex_lock(&watch->stop_mutex);
			watch->stop = 1;
			pthread_mutex_unlock(&watch->stop_mutex);
			stop_simulation(watch);
			return (NULL);
		}
		usleep(300);
	}
	return (NULL);
}
