/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nukanjan <nukanjan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:57 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 17:01:58 by nukanjan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_two(t_stack *s)
{
	if (s->a[0] > s->a[1])
		op_sa(s);
}

static void	sort_three(t_stack *s)
{
	int	a;
	int	b;
	int	c;

	a = s->a[0];
	b = s->a[1];
	c = s->a[2];
	if (a > b && b < c && a < c)
		op_sa(s);
	else if (a > b && b > c)
	{
		op_sa(s);
		op_rra(s);
	}
	else if (a > b && a > c)
		op_ra(s);
	else if (a < b && a < c)
	{
		op_sa(s);
		op_ra(s);
	}
	else
		op_rra(s);
}

static int	min_position(t_stack *s)
{
	int	i;
	int	min;

	i = 1;
	min = 0;
	while (i < s->size_a)
	{
		if (s->a[i] < s->a[min])
			min = i;
		i++;
	}
	return (min);
}

static void	bring_min_top(t_stack *s, int pos)
{
	if (pos <= s->size_a / 2)
		while (pos-- > 0)
			op_ra(s);
	else
		while (pos++ < s->size_a)
			op_rra(s);
}

void	sort_simple(t_stack *s)
{
	if (s->size_a == 2)
	{
		sort_two(s);
		return ;
	}
	while (s->size_a > 3)
	{
		bring_min_top(s, min_position(s));
		op_pb(s);
	}
	if (!is_sorted(s) && s->size_a == 3)
		sort_three(s);
	while (s->size_b > 0)
		op_pa(s);
}
