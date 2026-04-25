/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:29:19 by aamajjou          #+#    #+#             */
/*   Updated: 2026/04/25 18:13:22 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_time(void)
{
	struct timeval	t;

	gettimeofday(&t, NULL);
	return (((long)t.tv_sec * 1000) + (t.tv_usec / 1000));
}

void	request(t_coder *coder)
{
	t_cdr_node	cdr;
	t_data		*data;

	cdr.cdr = coder;
	data = coder->data;
	pthread_mutex_lock(&data->data_mtx);
	if (data->stop_simulation)
	{
		pthread_mutex_unlock(&data->data_mtx);
		return ;
	}
	coder->situation = WAITING;
	coder->took_them = 0;
	cdr.cdr_id = ++data->id_req;
	pthread_mutex_lock(&coder->cdr_mtx);
	if (coder->last_compile != 0)
		cdr.deadline = coder->last_compile + (long)data->time_to_burnout;
	else
		cdr.deadline = data->start_time + (long)data->time_to_burnout;
	pthread_mutex_unlock(&coder->cdr_mtx);
	insert(&data->t_heap, &cdr);
	while (!coder->took_them && !data->stop_simulation)
		pthread_cond_wait(&coder->cond_cdr, &data->data_mtx);
	pthread_mutex_unlock(&data->data_mtx);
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
	if (first != second)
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
	if (first != second)
		pthread_mutex_unlock(&second->dgl_mtx);
}

void	release_dongles(t_coder *coder)
{
	long	now;
	long	after;

	now = get_time();
	after = now + (long)coder->data->dongle_cooldown;
	lock_dongles_pair(coder);
	if (coder->left == coder->right)
	{
		coder->left->busy = 0;
		coder->left->available = after;
	}
	else
	{
		coder->left->busy = 0;
		coder->right->busy = 0;
		coder->left->available = after;
		coder->right->available = after;
	}
	unlock_dongles_pair(coder);
}
