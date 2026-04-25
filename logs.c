/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logs.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 18:17:12 by aamajjou          #+#    #+#             */
/*   Updated: 2026/04/25 18:18:05 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_line(t_data *data, long t, int id, const char *msg)
{
	pthread_mutex_lock(&data->prt_mtx);
	printf("%ld %d %s\n", t, id, msg);
	pthread_mutex_unlock(&data->prt_mtx);
}

void	log_take_dongles(t_coder *coder)
{
	long	time;

	time = get_time() - coder->data->start_time;
	log_line(coder->data, time, coder->id, "has taken a dongle");
	time = get_time() - coder->data->start_time;
	log_line(coder->data, time, coder->id, "has taken a dongle");
}

void	log_state(t_coder *coder, const char *str)
{
	long	t;

	pthread_mutex_lock(&coder->data->data_mtx);
	if (!coder->data->stop_simulation)
	{
		t = get_time() - coder->data->start_time;
		pthread_mutex_lock(&coder->data->prt_mtx);
		printf("%ld %d is %s\n", t, coder->id, str);
		pthread_mutex_unlock(&coder->data->prt_mtx);
	}
	pthread_mutex_unlock(&coder->data->data_mtx);
}
