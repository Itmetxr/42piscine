/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jthinsri <jthinsri@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:27 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 18:30:46 by jthinsri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	op_sa(t_stack *s)
{
	if (s->size_a > 1)
	{
		swap_stack(s->a, s->size_a);
		print_operation(s, 0, "sa");
	}
}

void	op_sb(t_stack *s)
{
	if (s->size_b > 1)
	{
		swap_stack(s->b, s->size_b);
		print_operation(s, 1, "sb");
	}
}

void	op_pb(t_stack *s)
{
	if (s->size_a > 0)
	{
		push_stack(s->a, &s->size_a, s->b, &s->size_b);
		print_operation(s, 4, "pb");
	}
}

void	op_pa(t_stack *s)
{
	if (s->size_b > 0)
	{
		push_stack(s->b, &s->size_b, s->a, &s->size_a);
		print_operation(s, 3, "pa");
	}
}
