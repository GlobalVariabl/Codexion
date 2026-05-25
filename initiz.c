/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initiz.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: magram <magram@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 15:42:09 by magram            #+#    #+#             */
/*   Updated: 2026/05/16 21:58:57 by magram           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((long long)tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

int	init_sim(t_data *data)
{
	data->start_time = get_time();
	data->stop = 0;
	pthread_mutex_init(&data->print_mutex, NULL);
	pthread_mutex_init(&data->stop_mutex, NULL);
	if (init_coders(data))
		return (1);
	if (init_dongles(data))
		return (1);
	return (0);
}

int	init_coders(t_data *data)
{
	int	i;

	data->coders = malloc(sizeof(t_coder) * data->num_coders);
	if (!data->coders)
		return (1);
	i = 0;
	while (i < data->num_coders)
	{
		data->coders[i].id = i + 1;
		data->coders[i].last_compile = data->start_time;
		data->coders[i].compile_count = 0;
		data->coders[i].left_id = i;
		data->coders[i].right_id = (i + 1) % data->num_coders;
		data->coders[i].data = data;
		pthread_mutex_init(&data->coders[i].code_mutex, NULL);
		i++;
	}
	return (0);
}

int	init_dongles(t_data *data)
{
	int	i;

	data->dongles = malloc(sizeof(t_dongle) * data->num_coders);
	if (!data->dongles)
		return (1);
	i = 0;
	while (i < data->num_coders)
	{
		pthread_mutex_init(&data->dongles[i].dongle_mutex, NULL);
		pthread_cond_init(&data->dongles[i].cond, NULL);
		data->dongles[i].available_time = 0;
		data->dongles[i].in_use = 0;
		pq_init(&data->dongles[i].queue, data->num_coders, data->use_edf);
		i++;
	}
	return (0);
}

int	pq_init(t_pqueue *pq, int capacity, int use_edf)
{
	pq->heap = malloc(sizeof(t_waiter) * capacity);
	if (!pq->heap)
		return (1);
	pq->size = 0;
	pq->capacity = capacity;
	pq->use_edf = use_edf;
	return (0);
}
