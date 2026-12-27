/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nukanjan <nukanjan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:08 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 17:01:09 by nukanjan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	print_bench(t_stack *s, double disorder, int strategy, int selected)
{
	bench_disorder(disorder);
	bench_strategy(strategy, selected);
	bench_counts(s);
}
