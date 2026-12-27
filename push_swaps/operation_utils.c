/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operation_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jthinsri <jthinsri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:21 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 18:30:29 by jthinsri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	print_operation(t_stack *s, int id, const char *name)
{
	s->ops[id]++;
	write(1, name, str_length(name));
	write(1, "\n", 1);
}

void	swap_stack(int *stack, int size)
{
	int	tmp;

	if (size > 1)
	{
		tmp = stack[0];
		stack[0] = stack[1];
		stack[1] = tmp;
	}
}

void	rotate_stack(int *stack, int size)
{
	int	first;
	int	i;

	if (size < 2)
		return ;
	first = stack[0];
	i = 0;
	while (i < size - 1)
	{
		stack[i] = stack[i + 1];
		i++;
	}
	stack[size - 1] = first;
}

void	reverse_stack(int *stack, int size)
{
	int	last;
	int	i;

	if (size < 2)
		return ;
	last = stack[size - 1];
	i = size - 1;
	while (i > 0)
	{
		stack[i] = stack[i - 1];
		i--;
	}
	stack[0] = last;
}

void	push_stack(int *from, int *from_size, int *to, int *to_size)
{
	int	i;

	i = *to_size;
	while (i > 0)
	{
		to[i] = to[i - 1];
		i--;
	}
	to[0] = from[0];
	(*to_size)++;
	i = 0;
	while (i < *from_size - 1)
	{
		from[i] = from[i + 1];
		i++;
	}
	(*from_size)--;
}
