/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_rotate.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jthinsri <jthinsri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:24 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 18:30:35 by jthinsri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	op_ra(t_stack *s)
{
	if (s->size_a > 1)
	{
		rotate_stack(s->a, s->size_a);
		print_operation(s, 5, "ra");
	}
}

void	op_rb(t_stack *s)
{
	if (s->size_b > 1)
	{
		rotate_stack(s->b, s->size_b);
		print_operation(s, 6, "rb");
	}
}

void	op_rra(t_stack *s)
{
	if (s->size_a > 1)
	{
		reverse_stack(s->a, s->size_a);
		print_operation(s, 8, "rra");
	}
}

void	op_rrb(t_stack *s)
{
	if (s->size_b > 1)
	{
		reverse_stack(s->b, s->size_b);
		print_operation(s, 9, "rrb");
	}
}
