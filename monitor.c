/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:29:13 by aamajjou          #+#    #+#             */
/*   Updated: 2026/05/23 20:28:50 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	can_grant_dongles(t_coder *c, long now)
{
	t_dongle	*l;
	t_dongle	*r;
	int			ok;

	l = c->left;
	r = c->right;
	if (!l || !r)
		return (0);
	lock_dongles_pair(c);
	if (l == r)
		ok = (!l->busy && now >= l->available);
	else
		ok = (!l->busy && now >= l->available && !r->busy
				&& now >= r->available);
	unlock_dongles_pair(c);
	return (ok);
}

int	all_coders_done(t_data *data, t_coder **coders)
{
	int	i;

	i = 0;
	while (i < data->number_of_coders)
	{
		pthread_mutex_lock(&coders[i]->cdr_mtx);
		if (coders[i]->compiled < data->number_of_compiles_required)
		{
			pthread_mutex_unlock(&coders[i]->cdr_mtx);
			return (0);
		}
		pthread_mutex_unlock(&coders[i]->cdr_mtx);
		i++;
	}
	return (1);
}

static int	check_simulation_status(t_data *data, t_coder **coders)
{
	pthread_mutex_lock(&data->data_mtx);
	if (data->stop_simulation)
	{
		pthread_mutex_unlock(&data->data_mtx);
		return (0);
	}
	if (all_coders_done(data, coders))
	{
		data->stop_simulation = 1;
		wake_all_waiting(data, coders);
		pthread_mutex_unlock(&data->data_mtx);
		return (0);
	}
	check_burnout(data, coders);
	if (!data->stop_simulation)
		try_grant_dongles(data);
	pthread_mutex_unlock(&data->data_mtx);
	usleep(100);
	return (1);
}

void	*monitor_routine(void *args)
{
	t_monitor_args	*m;
	t_data			*data;
	t_coder			**coders;

	m = (t_monitor_args *)args;
	data = m->data;
	coders = m->coders;
	while (1)
	{
		if (!check_simulation_status(data, coders))
			break ;
	}
	return (NULL);
}
