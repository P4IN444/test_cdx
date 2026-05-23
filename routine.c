/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 18:08:12 by aamajjou          #+#    #+#             */
/*   Updated: 2026/05/23 20:23:31 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	check_sim_stopped(t_data *data)
{
	int	done;

	pthread_mutex_lock(&data->data_mtx);
	done = data->stop_simulation;
	pthread_mutex_unlock(&data->data_mtx);
	return (done);
}

static void	execute_compile(t_coder *coder)
{
	log_take_dongles(coder);
	pthread_mutex_lock(&coder->data->data_mtx);
	pthread_mutex_lock(&coder->cdr_mtx);
	coder->last_compile = get_time();
	coder->situation = COMPILING;
	pthread_mutex_unlock(&coder->cdr_mtx);
	pthread_mutex_unlock(&coder->data->data_mtx);
	log_state(coder, "compiling");
	smart_sleep(coder, coder->data->time_to_compile);
}

static void	execute_debug_refactor(t_coder *coder)
{
	release_dongles(coder);
	pthread_mutex_lock(&coder->cdr_mtx);
	coder->compiled++;
	coder->situation = DEBUGGING;
	pthread_mutex_unlock(&coder->cdr_mtx);
	log_state(coder, "debugging");
	smart_sleep(coder, coder->data->time_to_debug);
	pthread_mutex_lock(&coder->cdr_mtx);
	coder->situation = REFACTORING;
	pthread_mutex_unlock(&coder->cdr_mtx);
	log_state(coder, "refactoring");
	smart_sleep(coder, coder->data->time_to_refactor);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	long	compile_time;
	long	cooldown_time;

	coder = (t_coder *)arg;
	compile_time = coder->data->time_to_compile;
	cooldown_time = coder->data->dongle_cooldown;
	if (!(coder->id % 2))
		smart_sleep(coder, (compile_time + cooldown_time) * 0.5);
	while (1)
	{
		if (check_sim_stopped(coder->data))
			break ;
		request(coder);
		if (check_sim_stopped(coder->data))
			break ;
		execute_compile(coder);
		if (check_sim_stopped(coder->data))
			break ;
		execute_debug_refactor(coder);
	}
	return (NULL);
}
