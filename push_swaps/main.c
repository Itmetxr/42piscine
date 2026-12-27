/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nukanjan <nukanjan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:11 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 17:01:12 by nukanjan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	select_strategy(int strategy, double disorder)
{
	if (strategy != ADAPTIVE)
		return (strategy);
	if (disorder < 0.2)
		return (SIMPLE);
	if (disorder < 0.5)
		return (MEDIUM);
	return (COMPLEX);
}

static void	run_sort(t_stack *s, int strategy)
{
	if (strategy == SIMPLE)
		sort_simple(s);
	else if (strategy == MEDIUM)
		sort_medium(s);
	else
		sort_complex(s);
}

static void	process_stack(t_stack *s, int strategy, int bench)
{
	double	disorder;
	int		selected;

	if (s->size_a == 0)
		return ;
	disorder = compute_disorder(s);
	index_stack(s);
	selected = select_strategy(strategy, disorder);
	if (!is_sorted(s))
		run_sort(s, selected);
	if (bench)
		print_bench(s, disorder, strategy, selected);
}

int	main(int argc, char **argv)
{
	t_stack	s;
	int		bench;
	int		strategy;

	if (argc == 1)
		return (0);
	s = (t_stack){0};
	strategy = ADAPTIVE;
	if (!parse_input(argc, argv, &s, &bench, &strategy))
	{
		free_stack(&s);
		write_error();
		return (1);
	}
	process_stack(&s, strategy, bench);
	free_stack(&s);
	return (0);
}
