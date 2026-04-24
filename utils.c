#include "codexion.h"

void log_line(t_data *data, long t, int id, const char *msg)
{
	pthread_mutex_lock(&data->prt_mtx);
	printf("%ld %d %s\n", t, id, msg);
	pthread_mutex_unlock(&data->prt_mtx);
}

void check_burnout(t_data *data, t_coder **coders)
{
	int i;

	i = 0;
	while (i < data->number_of_coders && !data->stop_simulation)
	{
		t_coder *coder;
		long ref;
		long now;

		pthread_mutex_lock(&coders[i]->cdr_mtx);
		coder = coders[i];
		if (coder->situation == COMPILING)
		{
			pthread_mutex_unlock(&coders[i]->cdr_mtx);
			i++;
			continue;
		}
		ref = coder->last_compile;
		if (ref == 0)
			ref = data->start_time;
		now = get_time();
		if (now - ref >= (long)data->time_to_burnout)
		{
			log_line(data, now - data->start_time, coder->id, "burned out");
			data->stop_simulation = 1;
			pthread_mutex_unlock(&coders[i]->cdr_mtx);

			wake_all_waiting(data, coders);
			return;
		}
		pthread_mutex_unlock(&coders[i]->cdr_mtx);
		i++;
	}
}

void log_take_dongles(t_coder *coder)
{
	long time;

	time = get_time() - coder->data->start_time;
	log_line(coder->data, time, coder->id, "has taken a dongle");
	time = get_time() - coder->data->start_time;
	log_line(coder->data, time, coder->id, "has taken a dongle");
}

void wake_all_waiting(t_data *data, t_coder **coders)
{
	int i;

	i = 0;
	while (i < data->number_of_coders)
	{
		pthread_cond_signal(&coders[i]->cond_cdr);
		i++;
	}
}

void smart_sleep(t_coder *coder, long time)
{
	long now = get_time();

	pthread_mutex_lock(&coder->data->data_mtx);

	while (!coder->data->stop_simulation)
	{
		long current = get_time();
		long remaining = time - (current - now);

		if (remaining <= 0)
			break;

		struct timespec ts;
		clock_gettime(CLOCK_REALTIME, &ts);

		ts.tv_sec += remaining / 1000;
		ts.tv_nsec += (remaining % 1000) * 1000000;

		if (ts.tv_nsec >= 1000000000)
		{
			ts.tv_sec += 1;
			ts.tv_nsec -= 1000000000;
		}

		int ret = pthread_cond_timedwait(
			&coder->cond_cdr,
			&coder->data->data_mtx,
			&ts);

		if (ret == ETIMEDOUT)
			break;
	}

	pthread_mutex_unlock(&coder->data->data_mtx);
}

void log_state(t_coder *coder, const char *str)
{
	long t;

	pthread_mutex_lock(&coder->data->data_mtx);
	if (!coder->data->stop_simulation)
	{
		t = get_time() - coder->data->start_time;
		pthread_mutex_lock(&coder->data->prt_mtx);
		printf("%ld %d is %s\n", t, coder->id, str);
		// fflush(stdout);
		pthread_mutex_unlock(&coder->data->prt_mtx);
	}
	pthread_mutex_unlock(&coder->data->data_mtx);
}

void sig_stop_all(t_data *data, t_coder **coders)
{
	pthread_mutex_lock(&data->data_mtx);
	data->stop_simulation = 1;
	wake_all_waiting(data, coders);
	pthread_mutex_unlock(&data->data_mtx);
}
