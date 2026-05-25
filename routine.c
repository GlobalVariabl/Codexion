/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: magram <magram@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 19:19:38 by magram            #+#    #+#             */
/*   Updated: 2026/05/22 23:09:34 by magram           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	smart_sleep(t_data *data, long long duration_ms)
{
	long long	start;

	start = get_time();
	while ((get_time() - start) < duration_ms)
	{
		if (is_stop(data))
		{
			return (0);
		}
		usleep(1000);
	}
	return (1);
}

static int	do_compile(t_data *data, t_coder *code, int first, int second)
{
	if (is_stop(data))
	{
		release_dongle(&data->dongles[first], data);
		release_dongle(&data->dongles[second], data);
		return (0);
	}
	pthread_mutex_lock(&code->code_mutex);
	code->last_compile = get_time();
	pthread_mutex_unlock(&code->code_mutex);
	log_state(data, code->id, "is compiling");
	if (!smart_sleep(data, data->time_to_compile))
	{
		release_dongle(&data->dongles[first], data);
		release_dongle(&data->dongles[second], data);
		return (0);
	}
	release_dongle(&data->dongles[first], data);
	release_dongle(&data->dongles[second], data);
	pthread_mutex_lock(&code->code_mutex);
	code->compile_count++;
	pthread_mutex_unlock(&code->code_mutex);
	return (1);
}

static int	do_rest(t_data *data, t_coder *code)
{
	if (is_stop(data))
		return (0);
	log_state(data, code->id, "is debugging");
	if (!smart_sleep(data, data->time_to_debug))
		return (0);
	if (is_stop(data))
		return (0);
	log_state(data, code->id, "is refactoring");
	if (!smart_sleep(data, data->time_to_refactor))
		return (0);
	return (1);
}

static int	do_cycle(t_data *data, t_coder *code)
{
	int			first;
	int			second;
	long long	deadline;

	pthread_mutex_lock(&code->code_mutex);
	deadline = code->last_compile + data->time_to_burnout;
	pthread_mutex_unlock(&code->code_mutex);
	acquire_both(code, &first, &second);
	if (!take_dongle(data, first, code->id, deadline))
		return (1);
	if (!take_dongle(data, second, code->id, deadline))
	{
		release_dongle(&data->dongles[first], data);
		return (1);
	}
	if (!do_compile(data, code, first, second))
		return (0);
	return (do_rest(data, code));
}

void	*coder_routine(void *arg)
{
	t_coder		*code;
	t_data		*data;

	code = (t_coder *)arg;
	data = code->data;
	usleep(((code->id - 1) % 20) * 1000);
	while (1)
	{
		pthread_mutex_lock(&code->code_mutex);
		if (code->compile_count >= data->compiles_required || is_stop(data))
		{
			pthread_mutex_unlock(&code->code_mutex);
			return (NULL);
		}
		pthread_mutex_unlock(&code->code_mutex);
		if (!do_cycle(data, code))
			return (NULL);
	}
	return (NULL);
}
