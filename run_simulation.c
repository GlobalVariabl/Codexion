/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_simulation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: magram <magram@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 15:44:21 by magram            #+#    #+#             */
/*   Updated: 2026/05/22 23:03:41 by magram           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	run_simulation(t_data *data)
{
	int	i;

	if (pthread_create(&data->monitor, NULL, monitor_routine, data))
		return (1);
	i = 0;
	while (i < data->num_coders)
	{
		if (pthread_create(&data->coders[i].thread, NULL,
				coder_routine, &data->coders[i]))
			return (1);
		i++;
	}
	pthread_join(data->monitor, NULL);
	i = 0;
	while (i < data->num_coders)
	{
		pthread_join(data->coders[i].thread, NULL);
		i++;
	}
	return (0);
}

static void	cleanup_dongles(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_coders)
	{
		pthread_mutex_destroy(&data->dongles[i].dongle_mutex);
		pthread_cond_destroy(&data->dongles[i].cond);
		pq_free(&data->dongles[i].queue);
		i++;
	}
	free(data->dongles);
	data->dongles = NULL;
}

void	cleanup_simulation(t_data *data)
{
	int	i;

	if (!data)
		return ;
	if (data->coders)
	{
		i = 0;
		while (i < data->num_coders)
		{
			pthread_mutex_destroy(&data->coders[i].code_mutex);
			i++;
		}
		free(data->coders);
		data->coders = NULL;
	}
	if (data->dongles)
	{
		cleanup_dongles(data);
	}
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->stop_mutex);
}

void	acquire_both(t_coder *code, int *first, int *second)
{
	if (code->left_id < code->right_id)
	{
		*first = code->left_id;
		*second = code->right_id;
	}
	else
	{
		*first = code->right_id;
		*second = code->left_id;
	}
}
