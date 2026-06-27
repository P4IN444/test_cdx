/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:29:10 by aamajjou          #+#    #+#             */
/*   Updated: 2026/07/12 16:21:43 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	setup_world(t_data *data, t_dongle ***usbs_out,
		t_coder ***coders_out)
{
	t_dongle	**usbs;
	t_coder		**coders;

	usbs = create_usbs(data);
	if (!usbs)
		return (-1);
	coders = create_coders(data, usbs);
	if (!coders)
		return (-1);
	*usbs_out = usbs;
	*coders_out = coders;
	return (0);
}

int	init_world(t_data *data, t_dongle ***usbs, t_coder ***coders)
{
	heap_init(&data->t_heap);
	if (pthread_mutex_init(&data->prt_mtx, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&data->data_mtx, NULL) != 0)
	{
		pthread_mutex_destroy(&data->prt_mtx);
		return (1);
	}
	if (setup_world(data, usbs, coders) != 0)
	{
		pthread_mutex_destroy(&data->prt_mtx);
		pthread_mutex_destroy(&data->data_mtx);
		return (1);
	}
	return (0);
}

int	start_coders(t_data *data, t_coder **coders)
{
	int	i;
	int	j;

	i = -1;
	while (++i < data->number_of_coders)
	{
		if (pthread_create(&coders[i]->tid, NULL, coder_routine,
				coders[i]) != 0)
		{
			sig_stop_all(data, coders);
			j = -1;
			while (++j < i)
				pthread_join(coders[j]->tid, NULL);
			return (1);
		}
	}
	return (0);
}

int	start_simulation(t_data *data, t_dongle **usbs, t_coder **coders)
{
	t_monitor_args	margs;
	pthread_t		monitor;
	int				i;

	if (start_coders(data, coders) != 0)
	{
		cleanup(data, usbs, coders);
		return (1);
	}
	margs.data = data;
	margs.coders = coders;
	i = -1;
	if (pthread_create(&monitor, NULL, monitor_routine, &margs) != 0)
	{
		sig_stop_all(data, coders);
		while (++i < data->number_of_coders)
			pthread_join(coders[i]->tid, NULL);
		cleanup(data, usbs, coders);
		return (1);
	}
	while (++i < data->number_of_coders)
		pthread_join(coders[i]->tid, NULL);
	pthread_join(monitor, NULL);
	cleanup(data, usbs, coders);
	return (0);
}

int	main(int argc, char **argv)
{
	t_data		data;
	t_dongle	**usbs;
	t_coder		**coders;

	memset(&data, 0, sizeof(data));
	if (parse_args(argc, argv, &data) != 0)
	{
		fprintf(stderr, "you have to use like this: %s "
			"[1]-number_of_coders(positive number) "
			"[2]-time_to_burnout(positive number) "
			"[3]-time_to_compile(positive number) "
			"[4]-time_to_debug(positive number) "
			"[5]-time_to_refactor(positive number) "
			"[6]-number_of_compiles(positive number) "
			"[7]-required dongle_cooldown(positive number) "
			"[8]-scheduler"
			"{fifo|edf}\n", argv[0]);
		return (1);
	}
	if (init_world(&data, &usbs, &coders) != 0)
		return (1);
	data.start_time = get_time();
	data.stop_simulation = 0;
	return (start_simulation(&data, usbs, coders));
}
