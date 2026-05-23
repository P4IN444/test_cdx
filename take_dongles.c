/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   take_dongles.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 16:33:24 by aamajjou          #+#    #+#             */
/*   Updated: 2026/05/22 17:50:55 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	mark_busy(t_coder *c)
{
	t_dongle	*l;
	t_dongle	*r;

	l = c->left;
	r = c->right;
	lock_dongles_pair(c);
	if (l == r)
		l->busy = 1;
	else
	{
		l->busy = 1;
		r->busy = 1;
	}
	unlock_dongles_pair(c);
}

static void	grant_and_wake(t_coder *cdr, long now)
{
	mark_busy(cdr);
	pthread_mutex_lock(&cdr->cdr_mtx);
	cdr->last_compile = now;
	cdr->situation = COMPILING;
	cdr->took_them = 1;
	pthread_mutex_unlock(&cdr->cdr_mtx);
	pthread_cond_broadcast(&cdr->cond_cdr);
}

static int	process_heap(t_data *data)
{
	t_cdr_node	cdr;
	long		now;
	int			moved;

	moved = 0;
	while (heap_size(&data->t_heap) > 0)
	{
		if (data->stop_simulation)
			break ;
		peek(&data->t_heap, &cdr);
		now = get_time();
		if (can_grant_dongles(cdr.cdr, now))
		{
			pop(&data->t_heap, &cdr);
			grant_and_wake(cdr.cdr, now);
			moved = 1;
		}
		else
			break ;
	}
	return (moved);
}

void	try_grant_dongles(t_data *data)
{
	int		moved;

	moved = 1;
	while (moved)
		moved = process_heap(data);
}
