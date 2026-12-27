/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nukanjan <nukanjan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:52 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 17:01:53 by nukanjan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_bits(int rank)
{
	int	bits;

	bits = 0;
	while ((rank - 1) >> bits)
		bits++;
	return (bits);
}

static void	sort_bit(t_stack *s, int bit)
{
	int	count;
	int	i;

	count = s->size_a;
	i = 0;
	while (i < count)
	{
		if (((s->a[0] >> bit) & 1) == 0)
			op_pb(s);
		else
			op_ra(s);
		i++;
	}
	while (s->size_b > 0)
		op_pa(s);
}

void	sort_complex(t_stack *s)
{
	int	bits;
	int	bit;

	bits = count_bits(s->rank);
	bit = 0;
	while (bit < bits)
	{
		sort_bit(s, bit);
		bit++;
	}
}
