/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:42:20 by aamajjou          #+#    #+#             */
/*   Updated: 2026/04/24 18:43:16 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	swap(t_cdr_node *a, t_cdr_node *b)
{
	t_cdr_node	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

void	heap_init(t_heap *h)
{
	h->arr = NULL;
	h->size = 0;
	h->capacity = 0;
}

size_t	heap_size(t_heap *h)
{
	return (h->size);
}

void	heap_free(t_heap *h)
{
	free(h->arr);
	h->arr = NULL;
	h->size = 0;
	h->capacity = 0;
}
