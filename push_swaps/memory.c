/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nukanjan <nukanjan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:19 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 17:01:20 by nukanjan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_stack(t_stack *s)
{
	free(s->a);
	free(s->b);
	s->a = NULL;
	s->b = NULL;
}

void	write_error(void)
{
	write(2, "Error\n", 6);
}
