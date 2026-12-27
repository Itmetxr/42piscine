/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_chunks.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nukanjan <nukanjan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:15 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 17:01:16 by nukanjan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_chunk_value(t_stack *s, int low, int high)
{
	int	i;

	i = 0;
	while (i < s->size_a)
	{
		if (s->a[i] >= low && s->a[i] < high)
			return (i);
		i++;
	}
	return (-1);
}

static void	bring_a_top(t_stack *s, int pos)
{
	if (pos <= s->size_a / 2)
		while (pos-- > 0)
			op_ra(s);
	else
		while (pos++ < s->size_a)
			op_rra(s);
}

static void	move_chunk(t_stack *s, int low, int high, int chunk_size)
{
	int	pos;

	pos = find_chunk_value(s, low, high);
	while (pos >= 0)
	{
		bring_a_top(s, pos);
		op_pb(s);
		if (s->b[0] < low + chunk_size / 2)
			op_rb(s);
		pos = find_chunk_value(s, low, high);
	}
}

void	sort_chunks(t_stack *s)
{
	int	chunks;
	int	chunk_size;
	int	chunk;
	int	low;

	chunks = 1;
	while (chunks * chunks < s->rank)
		chunks++;
	chunk_size = (s->rank + chunks - 1) / chunks;
	chunk = 0;
	while (chunk < chunks)
	{
		low = chunk * chunk_size;
		move_chunk(s, low, low + chunk_size, chunk_size);
		chunk++;
	}
}
