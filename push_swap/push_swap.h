#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>

typedef struct s_stack
{
	int	*a;
	int	*b;
	int	rank;
	int	size_a;
	int	size_b;
	int	capacity;
	long	ops[11];
} t_stack;

int		parse_input(int argc, char **argv, t_stack *s, int *bench, int *strategy);
void		free_stack(t_stack *s);
void		index_stack(t_stack *s);
double		compute_disorder(t_stack *s);
void		sort_simple(t_stack *s);
void		sort_medium(t_stack *s);
void		sort_complex(t_stack *s);
void		sort_three(t_stack *s);
void		print_bench(t_stack *s, double disorder, int strategy, int selected);
void		write_error(void);

#endif
