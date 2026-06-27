/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:29:22 by aamajjou          #+#    #+#             */
/*   Updated: 2026/07/12 16:30:25 by aamajjou         ###   ########.fr       */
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
	if (now - ref > (long)data->time_to_burnout)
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

void	sig_stop_all(t_data *data, t_coder **coders)
{
	pthread_mutex_lock(&data->data_mtx);
	data->stop_simulation = 1;
	wake_all_waiting(data, coders);
	pthread_mutex_unlock(&data->data_mtx);
}

long	get_time(void)
{
	struct timeval	t;

	gettimeofday(&t, NULL);
	return (((long)t.tv_sec * 1000) + (t.tv_usec / 1000));
}
