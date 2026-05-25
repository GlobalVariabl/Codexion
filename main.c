/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: magram <magram@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 01:57:17 by magram            #+#    #+#             */
/*   Updated: 2026/05/12 02:05:03 by magram           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	pass_inpt(t_data *s_data, char *input[])
{
	s_data->num_coders = atoi(input[0]);
	s_data->time_to_burnout = atoi(input[1]);
	s_data->time_to_compile = atoi(input[2]);
	s_data->time_to_debug = atoi(input[3]);
	s_data->time_to_refactor = atoi(input[4]);
	s_data->compiles_required = atoi(input[5]);
	s_data->dongle_cooldown = atoi(input[6]);
	if (strcmp(input[7], "edf") == 0)
		s_data->use_edf = 1;
	else
		s_data->use_edf = 0;
	if (s_data->num_coders < 1 || s_data->time_to_burnout < 0
		|| s_data->time_to_compile < 0 || s_data->time_to_debug < 0
		|| s_data->time_to_refactor < 0 || s_data->compiles_required < 0
		|| s_data->dongle_cooldown < 0)
		return (1);
	return (0);
}

static int	is_valid_uint(const char *s)
{
	int	i;

	i = 0;
	if (!s || s[0] == '\0')
		return (0);
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static int	parse_args(int len, char *input[], t_data *s_data)
{
	int	i;

	i = 0;
	if (len != 8)
		return (1);
	while (i < 7)
	{
		if (!is_valid_uint(input[i]))
			return (1);
		i++;
	}
	if ((strcmp(input[7], "fifo") != 0 && strcmp(input[7], "edf") != 0))
		return (1);
	if (pass_inpt(s_data, input))
		return (1);
	return (0);
}

int	main(int argc, char *argv[])
{
	t_data	argum;

	memset(&argum, 0, sizeof(t_data));
	if (parse_args(argc - 1, (argv + 1), &argum) != 0)
	{
		printf("Reject invalid inputs\n");
		return (1);
	}
	if (init_sim(&argum))
	{
		printf("Initialization failed\n");
		cleanup_simulation(&argum);
		return (1);
	}
	if (run_simulation(&argum))
	{
		printf("Simulation failed\n");
		cleanup_simulation(&argum);
		return (1);
	}
	cleanup_simulation(&argum);
	return (0);
}
