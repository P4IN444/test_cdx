/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   take_dogles.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 16:33:24 by aamajjou          #+#    #+#             */
/*   Updated: 2026/04/25 16:36:36 by aamajjou         ###   ########.fr       */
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

static int	process_heap(t_data *data, t_heap *buffer)
{
	t_cdr_node	cdr;
	long		now;
	int			moved;

	moved = 0;
	while (heap_size(&data->t_heap) > 0)
	{
		pop(&data->t_heap, &cdr);
		now = get_time();
		if (!data->stop_simulation && can_grant_dongles(cdr.cdr, now))
		{
			grant_and_wake(cdr.cdr, now);
			moved = 1;
		}
		else
			insert(buffer, &cdr);
	}
	return (moved);
}

static void	restore_heap(t_heap *dest, t_heap *src)
{
	t_cdr_node	tmp;

	while (heap_size(src) > 0)
	{
		pop(src, &tmp);
		insert(dest, &tmp);
	}
}

void	try_grant_dongles(t_data *data)
{
	t_heap	buffer;
	int		moved;

	heap_init(&buffer);
	moved = 1;
	while (moved)
	{
		moved = process_heap(data, &buffer);
		restore_heap(&data->t_heap, &buffer);
	}
	heap_free(&buffer);
}
