/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:29:07 by aamajjou          #+#    #+#             */
/*   Updated: 2026/07/12 16:37:32 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	check_priority(t_data *data, t_cdr_node *a, t_cdr_node *b)
{
	if (data->scheduler_type == 0)
	{
		if (a->cdr_id != b->cdr_id)
			return (a->cdr_id < b->cdr_id);
		return (a->cdr->id < b->cdr->id);
	}
	if (a->deadline != b->deadline)
		return (a->deadline < b->deadline);
	else if (a->cdr->compiled != b->cdr->compiled)
		return (a->cdr->compiled < b->cdr->compiled);
	else if (a->cdr_id != b->cdr_id)
		return (a->cdr_id < b->cdr_id);
	return (a->cdr->id < b->cdr->id);
}

void	heap(t_heap *h, int i)
{
	int	largest;
	int	left;
	int	right;

	largest = i;
	left = 2 * i + 1;
	right = 2 * i + 2;
	if (left < h->size && check_priority(h->arr->cdr->data, &h->arr[left],
			&h->arr[largest]))
		largest = left;
	if (right < h->size && check_priority(h->arr->cdr->data, &h->arr[right],
			&h->arr[largest]))
		largest = right;
	if (largest != i)
	{
		swap(&h->arr[largest], &h->arr[i]);
		heap(h, largest);
	}
}

int	grow_up(t_heap *h)
{
	t_cdr_node	*new_arr;
	long		new_capacity;

	if (h->size == 0)
		new_capacity = 10;
	else
		new_capacity = h->size * 2;
	new_arr = malloc(sizeof(t_cdr_node) * new_capacity);
	if (!new_arr)
		return (-1);
	if (h->arr)
		memcpy(new_arr, h->arr, sizeof(t_cdr_node) * h->size);
	free(h->arr);
	h->arr = new_arr;
	h->capacity = new_capacity;
	return (0);
}

int	insert(t_heap *h, t_cdr_node *element)
{
	int	parent;
	int	cur;

	if (h->size == h->capacity && grow_up(h) != 0)
		return (-1);
	h->arr[h->size] = *element;
	h->size += 1;
	cur = h->size - 1;
	while (cur != 0)
	{
		parent = (cur - 1) / 2;
		if (check_priority(h->arr->cdr->data, &h->arr[cur], &h->arr[parent]))
		{
			swap(&h->arr[cur], &h->arr[parent]);
			cur = parent;
		}
		else
			break ;
	}
	return (0);
}

int	pop(t_heap *h, t_cdr_node *out)
{
	if (h->size == 0)
		return (-1);
	if (out)
		*out = h->arr[0];
	h->arr[0] = h->arr[h->size - 1];
	h->size--;
	if (h->size)
		heap(h, 0);
	return (0);
}
