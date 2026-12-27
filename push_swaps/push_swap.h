/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nukanjan <nukanjan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:44 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 18:40:47 by nukanjan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_stack
{
	int		*a;
	int		*b;
	int		size_a;
	int		size_b;
	int		capacity;
	int		rank;
	long	ops[11];
}	t_stack;

enum e_strategy
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE
};

int		parse_input(int argc, char **argv, t_stack *s, int *bench,
			int *strategy);
int		parse_values(const char *arg, t_stack *s);
int		str_length(const char *str);
void	free_stack(t_stack *s);
void	write_error(void);
void	print_operation(t_stack *s, int id, const char *name);
void	swap_stack(int *stack, int size);
void	rotate_stack(int *stack, int size);
void	reverse_stack(int *stack, int size);
void	push_stack(int *from, int *from_size, int *to, int *to_size);
void	index_stack(t_stack *s);
double	compute_disorder(t_stack *s);
int		is_sorted(t_stack *s);
void	op_sa(t_stack *s);
void	op_sb(t_stack *s);
void	op_pb(t_stack *s);
void	op_pa(t_stack *s);
void	op_ra(t_stack *s);
void	op_rb(t_stack *s);
void	op_rra(t_stack *s);
void	op_rrb(t_stack *s);
void	sort_simple(t_stack *s);
void	sort_medium(t_stack *s);
void	sort_complex(t_stack *s);
void	print_bench(t_stack *s, double disorder, int strategy, int selected);
void	sort_chunks(t_stack *s);
void	bench_disorder(double disorder);
void	bench_strategy(int strategy, int selected);
void	bench_counts(t_stack *s);

#endif
