/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_format.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nukanjan <nukanjan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:04 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 18:47:27 by nukanjan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	bench_text(const char *str)
{
	while (*str)
	{
		write(2, str, 1);
		str++;
	}
}

void	bench_number(long long number)
{
	char	buffer[32];
	int		i;

	i = 0;
	if (number < 0)
	{
		bench_text("-");
		number = -number;
	}
	while (number > 0)
	{
		buffer[i++] = '0' + number % 10;
		number /= 10;
	}
	while (i > 0)
		write(2, &buffer[--i], 1);
}

void	bench_disorder(double disorder)
{
	long long	percent;

	percent = (long long)(disorder * 10000.0 + 0.5);
	bench_text("[bench] Disorder: ");
	bench_number(percent / 100);
	bench_text(".");
	if (percent % 100 < 10)
		bench_text("0");
	bench_number(percent % 100);
	bench_text("%\n");
}

void	bench_strategy(int strategy, int selected)
{
	const char	*names[4] = {"Simple", "Medium", "Complex", "Adaptive"};
	const char	*classes[3] = {"O(n^2)", "O(n*sqrt(n))", "O(n log n)"};

	bench_text("[bench] Strategy: ");
	bench_text(names[strategy]);
	if (strategy == ADAPTIVE)
	{
		bench_text(" -> ");
		bench_text(names[selected]);
	}
	bench_text(" (");
	bench_text(classes[selected]);
	bench_text(")\n");
}

void	bench_counts(t_stack *s)
{
	const char	*names[11] = {"sa", "sb", "ss", "pa", "pb", "ra", "rb",
		"rr", "rra", "rrb", "rrr"};
	long long	total;
	int			i;

	total = 0;
	i = 0;
	while (i < 11)
		total += s->ops[i++];
	bench_text("[bench] Total operations: ");
	bench_number(total);
	bench_text("\n");
	i = 0;
	while (i < 11)
	{
		bench_text("[bench] ");
		bench_text(names[i]);
		bench_text(": ");
		bench_number(s->ops[i++]);
		bench_text("\n");
	}
}
