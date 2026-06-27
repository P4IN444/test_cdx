/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:26:50 by aamajjou          #+#    #+#             */
/*   Updated: 2026/05/23 22:05:47 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	cleanup(t_data *data, t_dongle **usbs, t_coder **coders)
{
	int	i;

	heap_free(&data->t_heap);
	pthread_mutex_destroy(&data->prt_mtx);
	pthread_mutex_destroy(&data->data_mtx);
	i = 0;
	while (usbs && i < data->number_of_coders)
	{
		pthread_mutex_destroy(&usbs[i]->dgl_mtx);
		free(usbs[i]);
		i++;
	}
	free(usbs);
	i = 0;
	while (coders && i < data->number_of_coders)
	{
		pthread_cond_destroy(&coders[i]->cond_cdr);
		pthread_mutex_destroy(&coders[i]->cdr_mtx);
		free(coders[i]);
		i++;
	}
	free(coders);
}
