#include "codexion.h"

static t_dongle	*new_dongle(int idx)
{
	t_dongle	*d;

	d = malloc(sizeof(t_dongle));
	if (!d)
		return (NULL);
	memset(d, 0, sizeof(t_dongle));
	d->available = 0;
	d->busy = 0;
	if (pthread_mutex_init(&d->dgl_mtx, NULL) != 0)
	{
		free(d);
		return (NULL);
	}
	return (d);
}

static t_coder	*new_coder(t_data *data, t_dongle **usbs, int i)
{
	t_coder	*c;

	c = malloc(sizeof(t_coder));
	if (!c)
		return (NULL);
	memset(c, 0, sizeof(t_coder));
	c->id = i + 1;
	c->data = data;
	c->left = usbs[i];
	if (data->number_of_coders == 1)
		c->right = usbs[0];
	else
		c->right = usbs[(i + 1) % data->number_of_coders];
	if (pthread_cond_init(&c->cond_cdr, NULL) != 0 && pthread_mutex_init(&c->cdr_mtx, NULL) != 0)
	{
		free(c);
		return (NULL);
	}
	return (c);
}

static int	setup_world(t_data *data, t_dongle ***usbs_out, t_coder ***coders_out)
{
	t_dongle	**usbs;
	t_coder		**coders;
	int		i;

	usbs = malloc(sizeof(t_dongle *) * (size_t)data->number_of_coders);
	if (!usbs)
		return (-1);
	i = 0;
	while (i < data->number_of_coders)
	{
		usbs[i] = new_dongle(i);
		if (!usbs[i])
		{
			while (--i >= 0)
			{
				pthread_mutex_destroy(&usbs[i]->dgl_mtx);
				free(usbs[i]);
			}
			free(usbs);
			return (-1);
		}
		i++;
	}
	coders = malloc(sizeof(t_coder *) * (size_t)data->number_of_coders);
	if (!coders)
	{
		i = 0;
		while (i < data->number_of_coders)
		{
			pthread_mutex_destroy(&usbs[i]->dgl_mtx);
			pthread_mutex_destroy(&coders[i]->cdr_mtx);
			free(usbs[i]);
			i++;
		}
		free(usbs);
		return (-1);
	}
	i = 0;
	while (i < data->number_of_coders)
	{
		coders[i] = new_coder(data, usbs, i);
		if (!coders[i])
		{
			while (--i >= 0)
			{
				pthread_cond_destroy(&coders[i]->cond_cdr);
				free(coders[i]);
			}
			free(coders);
			i = 0;
			while (i < data->number_of_coders)
			{
				pthread_mutex_destroy(&usbs[i]->dgl_mtx);
				free(usbs[i]);
				i++;
			}
			free(usbs);
			return (-1);
		}
		i++;
	}
	*usbs_out = usbs;
	*coders_out = coders;
	return (0);
}

int	main(int argc, char **argv)
{
	t_data			data;
	t_dongle		**usbs;
	t_coder			**coders;
	t_monitor_args		margs;
	pthread_t		monitor;
	int			i;

	memset(&data, 0, sizeof(data));
	if (parse_args(argc, argv, &data) != 0)
	{
		fprintf(stderr, "usage: %s number_of_coders time_to_burnout "
			"time_to_compile time_to_debug time_to_refactor "
			"number_of_compiles_required dongle_cooldown "
			"{fifo|edf}\n", argv[0]);
		return (1);
	}
	data.start_time = get_time();
	data.stop_simulation = 0;

	heap_init(&data.t_heap);
	if (pthread_mutex_init(&data.prt_mtx, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&data.data_mtx, NULL) != 0)
	{
		pthread_mutex_destroy(&data.prt_mtx);
		return (1);
	}
	if (setup_world(&data, &usbs, &coders) != 0)
	{
		pthread_mutex_destroy(&data.prt_mtx);
		pthread_mutex_destroy(&data.data_mtx);
		return (1);
	}

	margs.data = &data;
	margs.coders = coders;
	if (pthread_create(&monitor, NULL, monitor_routine, &margs) != 0)
	{
		cleanup(&data, usbs, coders);
		return (1);
	}
	i = 0;
	while (i < data.number_of_coders)
	{
		if (pthread_create(&coders[i]->tid, NULL, coder_routine,
				coders[i]) != 0)
		{
			sig_stop_all(&data, coders);
			break ;
		}
		i++;
	}
	if (i < data.number_of_coders)
	{
		int	j;

		j = 0;
		while (j < i)
		{
			pthread_join(coders[j]->tid, NULL);
			j++;
		}
		pthread_join(monitor, NULL);
		cleanup(&data, usbs, coders);
		return (1);
	}
	i = 0;
	while (i < data.number_of_coders)
	{
		pthread_join(coders[i]->tid, NULL);
		i++;
	}
	pthread_join(monitor, NULL);
	cleanup(&data, usbs, coders);
	return (0);
}


