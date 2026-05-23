/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sleep.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:31:59 by aamajjou          #+#    #+#             */
/*   Updated: 2026/05/23 19:38:47 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	prepare_timespec(struct timespec *ts, long remaining)
{
	struct timeval now;
	
	gettimeofday(&now, NULL);
	ts->tv_sec = now.tv_sec;
	ts->tv_nsec = now.tv_usec * 1000;
	ts->tv_sec += remaining / 1000;
	ts->tv_nsec += (remaining % 1000) * 1000000;
	if (ts->tv_nsec >= 1000000000)
	{
		ts->tv_sec += 1;
		ts->tv_nsec -= 1000000000;
	}
}

void	smart_sleep(t_coder *coder, long time)
{
	long			now;
	long			current;
	long			remaining;
	struct timespec	ts;

	now = get_time();
	pthread_mutex_lock(&coder->data->data_mtx);
	while (!coder->data->stop_simulation)
	{
		current = get_time();
		remaining = time - (current - now);
		if (remaining <= 0)
			break ;
		prepare_timespec(&ts, remaining);
		if (pthread_cond_timedwait(&coder->cond_cdr, &coder->data->data_mtx,
				&ts) == ETIMEDOUT)
			break ;
	}
	pthread_mutex_unlock(&coder->data->data_mtx);
}
