/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: klucchin <klucchin@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/01 12:34:31 by klucchin          #+#    #+#             */
/*   Updated: 2026/07/28 17:26:53 by klucchin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Codexion.h"

void	heap_init(t_heap *h, int capacity)
{
	h->data = malloc(sizeof(t_request) * capacity);
	h->size = 0;
	h->capacity = capacity;
}

void	heap_destroy(t_heap *h)
{
	free(h->data);
	h->data = NULL;
	h->size = 0;
	h->capacity = 0;
}

static void	swap_req(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

static void	sift_up(t_heap *h, int i)
{
	int	parent;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (h->data[parent].priority <= h->data[i].priority)
			break ;
		swap_req(&h->data[parent], &h->data[i]);
		i = parent;
	}
}

static void	sift_down(t_heap *h, int i)
{
	int	left;
	int	right;
	int	smallest;

	while (1)
	{
		left = 2 * i + 1;
		right = 2 * i + 2;
		smallest = i;
		if (left < h->size && h->data[left].priority < h->data[smallest].priority)
			smallest = left;
		if (right < h->size && h->data[right].priority < h->data[smallest].priority)
			smallest = right;
		if (smallest == i)
			break ;
		swap_req(&h->data[i], &h->data[smallest]);
		i = smallest;
	}
}

void	heap_push(t_heap *h, t_request req)
{
	if (h->size >= h->capacity)
		return ; /* should not happen given fixed 2-waiter usage */
	h->data[h->size] = req;
	sift_up(h, h->size);
	h->size++;
}

t_request	heap_peek(t_heap *h)
{
	return (h->data[0]);
}

void	heap_pop(t_heap *h)
{
	if (h->size == 0)
		return ;
	h->size--;
	h->data[0] = h->data[h->size];
	sift_down(h, 0);
}

int	heap_is_empty(t_heap *h)
{
	return (h->size == 0);
}

int	heap_contains(t_heap *h, int coder_id)
{
	int	i;

	i = 0;
	while (i < h->size)
	{
		if (h->data[i].coder_id == coder_id)
			return (1);
		i++;
	}
	return (0);
}

void	heap_remove(t_heap *h, int coder_id)
{
	int	i;

	i = 0;
	while (i < h->size && h->data[i].coder_id != coder_id)
		i++;
	if (i == h->size)
		return ;
	h->size--;
	h->data[i] = h->data[h->size];
	sift_down(h, i);
	sift_up(h, i);
}