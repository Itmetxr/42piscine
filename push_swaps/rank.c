/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nukanjan <nukanjan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:47 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 17:01:48 by nukanjan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_values(int *values, int size)
{
	int	i;
	int	j;
	int	value;

	i = 1;
	while (i < size)
	{
		value = values[i];
		j = i - 1;
		while (j >= 0 && values[j] > value)
		{
			values[j + 1] = values[j];
			j--;
		}
		values[j + 1] = value;
		i++;
	}
}

static int	find_rank(int *values, int size, int value)
{
	int	i;

	i = 0;
	while (i < size && values[i] != value)
		i++;
	return (i);
}

void	index_stack(t_stack *s)
{
	int	*values;
	int	i;

	values = malloc(sizeof(int) * s->size_a);
	if (!values)
		exit(1);
	i = 0;
	while (i < s->size_a)
	{
		values[i] = s->a[i];
		i++;
	}
	sort_values(values, s->size_a);
	i = 0;
	while (i < s->size_a)
	{
		s->a[i] = find_rank(values, s->size_a, s->a[i]);
		i++;
	}
	s->rank = s->size_a;
	free(values);
}
