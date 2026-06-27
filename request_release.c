/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   request_release.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:29:19 by aamajjou          #+#    #+#             */
/*   Updated: 2026/07/12 16:30:17 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	register_request(t_coder *coder, t_data *data, t_cdr_node *cdr)
{
	cdr->cdr = coder;
	cdr->cdr_id = ++data->id_req;
	pthread_mutex_lock(&coder->cdr_mtx);
	cdr->deadline = data->start_time + (long)data->time_to_burnout;
	if (coder->last_compile != 0)
		cdr->deadline = coder->last_compile + (long)data->time_to_burnout;
	if (insert(&data->t_heap, cdr) == -1)
	{
		data->stop_simulation = 1;
		pthread_mutex_unlock(&coder->cdr_mtx);
		return (-1);
	}
	pthread_mutex_unlock(&coder->cdr_mtx);
	return (0);
}

int	request(t_coder *coder)
{
	t_cdr_node	cdr;
	t_data		*data;

	data = coder->data;
	pthread_mutex_lock(&data->data_mtx);
	if (data->stop_simulation)
	{
		pthread_mutex_unlock(&data->data_mtx);
		return (0);
	}
	coder->situation = WAITING;
	coder->took_them = 0;
	if (register_request(coder, data, &cdr) == -1)
	{
		pthread_mutex_unlock(&data->data_mtx);
		return (-1);
	}
	while (!coder->took_them && !data->stop_simulation)
		pthread_cond_wait(&coder->cond_cdr, &data->data_mtx);
	pthread_mutex_unlock(&data->data_mtx);
	return (0);
}

void	lock_dongles_pair(t_coder *coder)
{
	t_dongle	*a;
	t_dongle	*b;
	t_dongle	*first;
	t_dongle	*second;

	a = coder->left;
	b = coder->right;
	first = a;
	second = b;
	if (a > b)
	{
		first = b;
		second = a;
	}
	pthread_mutex_lock(&first->dgl_mtx);
	pthread_mutex_lock(&second->dgl_mtx);
}

void	unlock_dongles_pair(t_coder *coder)
{
	t_dongle	*a;
	t_dongle	*b;
	t_dongle	*first;
	t_dongle	*second;

	a = coder->left;
	b = coder->right;
	first = a;
	second = b;
	if (a > b)
	{
		first = b;
		second = a;
	}
	pthread_mutex_unlock(&first->dgl_mtx);
	pthread_mutex_unlock(&second->dgl_mtx);
}

void	release_dongles(t_coder *coder)
{
	long	now;
	long	after;

	if (!coder->left || !coder->right)
		return ;
	now = get_time();
	after = now + (long)coder->data->dongle_cooldown;
	lock_dongles_pair(coder);
	coder->left->busy = 0;
	coder->right->busy = 0;
	coder->left->available = after;
	coder->right->available = after;
	unlock_dongles_pair(coder);
}
