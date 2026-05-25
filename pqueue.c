/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pqueue.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: magram <magram@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 18:40:04 by magram            #+#    #+#             */
/*   Updated: 2026/05/16 22:11:57 by magram           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long long	pq_key(t_waiter *w, int use_edf)
{
	if (use_edf)
		return (w->deadline);
	return (w->arrival);
}

void	pq_swap(t_waiter *a, t_waiter *b)
{
	t_waiter	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	pq_free(t_pqueue *pq)
{
	free(pq->heap);
	pq->heap = NULL;
	pq->size = 0;
}

t_waiter	*pq_top(t_pqueue *pq)
{
	if (pq->size == 0)
		return (NULL);
	return (&pq->heap[0]);
}
