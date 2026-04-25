/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 19:49:16 by aamajjou          #+#    #+#             */
/*   Updated: 2026/04/25 19:27:25 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_dongle	*new_dongle(void)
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

t_coder	*new_coder(t_data *data, t_dongle **usbs, int i)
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
	if (pthread_cond_init(&c->cond_cdr, NULL) != 0
		|| pthread_mutex_init(&c->cdr_mtx, NULL) != 0)
	{
		free(c);
		return (NULL);
	}
	return (c);
}
