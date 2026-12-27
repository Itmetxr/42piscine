/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_metrics.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nukanjan <nukanjan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:02:00 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 17:02:02 by nukanjan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_stack *s)
{
	int	i;

	i = 0;
	while (i < s->size_a - 1)
	{
		if (s->a[i] > s->a[i + 1])
			return (0);
		i++;
	}
	return (1);
}

static long long	count_pairs(t_stack *s, long long *mistakes)
{
	long long	pairs;
	int			i;
	int			j;

	pairs = 0;
	i = 0;
	while (i < s->size_a)
	{
		j = i + 1;
		while (j < s->size_a)
		{
			pairs++;
			if (s->a[i] > s->a[j])
				(*mistakes)++;
			j++;
		}
		i++;
	}
	return (pairs);
}

double	compute_disorder(t_stack *s)
{
	long long	mistakes;
	long long	pairs;

	mistakes = 0;
	pairs = count_pairs(s, &mistakes);
	if (pairs == 0)
		return (0.0);
	return ((double)mistakes / (double)pairs);
}
