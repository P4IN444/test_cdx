/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 19:03:24 by aamajjou          #+#    #+#             */
/*   Updated: 2026/04/24 19:50:04 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_dongle	**create_usbs(t_data *data)
{
	t_dongle	**usbs;
	int			i;

	usbs = malloc(sizeof(t_dongle *) * (size_t)data->number_of_coders);
	if (!usbs)
		return (NULL);
	i = 0;
	while (i < data->number_of_coders)
	{
		usbs[i] = new_dongle();
		if (!usbs[i])
		{
			while (--i >= 0)
			{
				pthread_mutex_destroy(&usbs[i]->dgl_mtx);
				free(usbs[i]);
			}
			free(usbs);
			return (NULL);
		}
		i++;
	}
	return (usbs);
}

void	free_all_usbs(t_data *data, t_dongle **usbs)
{
	int	i;

	i = 0;
	while (i < data->number_of_coders)
	{
		pthread_mutex_destroy(&usbs[i]->dgl_mtx);
		free(usbs[i]);
		i++;
	}
	free(usbs);
}

t_coder	**free_partial_coders(t_data *data, t_dongle **usbs, t_coder **coders,
		int i)
{
	while (--i >= 0)
	{
		pthread_cond_destroy(&coders[i]->cond_cdr);
		pthread_mutex_destroy(&coders[i]->cdr_mtx);
		free(coders[i]);
	}
	free(coders);
	free_all_usbs(data, usbs);
	return (NULL);
}

t_coder	**create_coders(t_data *data, t_dongle **usbs)
{
	t_coder	**coders;
	int		i;

	coders = malloc(sizeof(t_coder *) * (size_t)data->number_of_coders);
	if (!coders)
	{
		free_all_usbs(data, usbs);
		return (NULL);
	}
	i = 0;
	while (i < data->number_of_coders)
	{
		coders[i] = new_coder(data, usbs, i);
		if (!coders[i])
			return (free_partial_coders(data, usbs, coders, i));
		i++;
	}
	return (coders);
}
