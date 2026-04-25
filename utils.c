/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:29:22 by aamajjou          #+#    #+#             */
/*   Updated: 2026/04/25 18:23:35 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	is_coder_burned_out(t_data *data, t_coder *coder)
{
	long	ref;
	long	now;

	pthread_mutex_lock(&coder->cdr_mtx);
	if (coder->situation == COMPILING)
	{
		pthread_mutex_unlock(&coder->cdr_mtx);
		return (0);
	}
	ref = coder->last_compile;
	if (ref == 0)
		ref = data->start_time;
	now = get_time();
	if (now - ref >= (long)data->time_to_burnout)
	{
		log_line(data, now - data->start_time, coder->id, "burned out");
		data->stop_simulation = 1;
		pthread_mutex_unlock(&coder->cdr_mtx);
		return (1);
	}
	pthread_mutex_unlock(&coder->cdr_mtx);
	return (0);
}

void	check_burnout(t_data *data, t_coder **coders)
{
	int	i;

	i = 0;
	while (i < data->number_of_coders && !data->stop_simulation)
	{
		if (is_coder_burned_out(data, coders[i]))
		{
			wake_all_waiting(data, coders);
			return ;
		}
		i++;
	}
}

void	wake_all_waiting(t_data *data, t_coder **coders)
{
	int	i;

	i = 0;
	while (i < data->number_of_coders)
	{
		pthread_cond_broadcast(&coders[i]->cond_cdr);
		i++;
	}
}

void	smart_sleep(t_coder *coder, long time)
{
	long			now;
	long			current;
	long			remaining;
	struct timespec	ts;
	int				ret;

	now = get_time();
	pthread_mutex_lock(&coder->data->data_mtx);
	while (!coder->data->stop_simulation)
	{
		current = get_time();
		remaining = time - (current - now);
		if (remaining <= 0)
			break ;
		clock_gettime(CLOCK_REALTIME, &ts);
		ts.tv_sec += remaining / 1000;
		ts.tv_nsec += (remaining % 1000) * 1000000;
		ret = pthread_cond_timedwait(&coder->cond_cdr, &coder->data->data_mtx,
				&ts);
		if (ret == ETIMEDOUT)
			break ;
	}
	pthread_mutex_unlock(&coder->data->data_mtx);
}

void	sig_stop_all(t_data *data, t_coder **coders)
{
	pthread_mutex_lock(&data->data_mtx);
	data->stop_simulation = 1;
	wake_all_waiting(data, coders);
	pthread_mutex_unlock(&data->data_mtx);
}
