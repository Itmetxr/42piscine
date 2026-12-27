/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nukanjan <nukanjan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:54 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 17:01:55 by nukanjan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_max_b(t_stack *s)
{
	int	i;
	int	max;

	i = 1;
	max = 0;
	while (i < s->size_b)
	{
		if (s->b[i] > s->b[max])
			max = i;
		i++;
	}
	return (max);
}

static void	bring_b_max_top(t_stack *s, int pos)
{
	if (pos <= s->size_b / 2)
		while (pos-- > 0)
			op_rb(s);
	else
		while (pos++ < s->size_b)
			op_rrb(s);
}

static void	restore_stack_a(t_stack *s)
{
	while (s->size_b > 0)
	{
		bring_b_max_top(s, find_max_b(s));
		op_pa(s);
	}
}

void	sort_medium(t_stack *s)
{
	sort_chunks(s);
	restore_stack_a(s);
}
