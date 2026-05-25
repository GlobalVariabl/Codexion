/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pqueue_plus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: magram <magram@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 22:02:49 by magram            #+#    #+#             */
/*   Updated: 2026/05/16 22:46:19 by magram           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	pq_compare(t_waiter *a, t_waiter *b, int use_edf)
{
	long long	key_a;
	long long	key_b;

	key_a = pq_key(a, use_edf);
	key_b = pq_key(b, use_edf);
	if (key_a != key_b)
	{
		if (key_a < key_b)
			return (-1);
		return (1);
	}
	if (a->coder_id < b->coder_id)
		return (-1);
	if (a->coder_id > b->coder_id)
		return (1);
	return (0);
}

void	pq_push(t_pqueue *pq, int coder_id,
				long long arrival, long long deadline)
{
	int	i;
	int	parent;

	if (pq->size >= pq->capacity)
		return ;
	pq->heap[pq->size].coder_id = coder_id;
	pq->heap[pq->size].arrival = arrival;
	pq->heap[pq->size].deadline = deadline;
	i = pq->size;
	pq->size++;
	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (pq_compare(&pq->heap[parent], &pq->heap[i], pq->use_edf) > 0)
		{
			pq_swap(&pq->heap[parent], &pq->heap[i]);
			i = parent;
		}
		else
			break ;
	}
}

static void	heapify_down(t_pqueue *pq, int i)
{
	int	left;
	int	right;
	int	smallest;

	while (1)
	{
		left = 2 * i + 1;
		right = 2 * i + 2;
		smallest = i;
		if (left < pq->size && pq_compare(&pq->heap[left],
				&pq->heap[smallest], pq->use_edf) < 0)
			smallest = left;
		if (right < pq->size && pq_compare(&pq->heap[right],
				&pq->heap[smallest], pq->use_edf) < 0)
			smallest = right;
		if (smallest == i)
			break ;
		pq_swap(&pq->heap[i], &pq->heap[smallest]);
		i = smallest;
	}
}

void	pq_pop(t_pqueue *pq)
{
	int	i;

	if (pq->size == 0)
		return ;
	pq->size--;
	if (pq->size > 0)
		pq->heap[0] = pq->heap[pq->size];
	i = 0;
	heapify_down(pq, i);
}

void	pq_remove(t_pqueue *pq, int coder_id)
{
	int	i;

	i = 0;
	while (i < pq->size)
	{
		if (pq->heap[i].coder_id == coder_id)
		{
			pq->size--;
			if (i < pq->size)
			{
				pq->heap[i] = pq->heap[pq->size];
				heapify_down(pq, i);
			}	
			return ;
		}
		i++;
	}
}
