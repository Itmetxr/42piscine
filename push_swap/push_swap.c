#include "push_swap.h"

static int	str_equal(const char *a, const char *b)
{
	while (*a && *a == *b) { a++; b++; }
	return (*a == *b);
}

static int	str_length(const char *s)
{
	int	n;
	n = 0;
	while (s[n]) n++;
	return (n);
}

enum e_strategy { SIMPLE, MEDIUM, COMPLEX, ADAPTIVE };
enum e_op { SA, SB, SS, PA, PB, RA, RB, RR, RRA, RRB, RRR };

static void	putstr_fd(const char *str, int fd)
{
	while (*str)
		write(fd, str++, 1);
}

void	write_error(void)
{
	putstr_fd("Error\n", 2);
}

static int	is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\r'
		|| c == '\v' || c == '\f');
}

static int	parse_number(const char *str, int *value)
{
	long long	n;
	int			sign;

	n = 0;
	sign = 1;
	if (*str == '+' || *str == '-')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	if (!*str)
		return (0);
	while (*str)
	{
		if (*str < '0' || *str > '9')
			return (0);
		if (n > 214748364LL)
			return (0);
		n = n * 10 + (*str - '0');
		if ((sign == 1 && n > INT_MAX)
			|| (sign == -1 && n > 2147483648LL))
			return (0);
		str++;
	}
	*value = (int)(n * sign);
	return (1);
}

static int	append_value(t_stack *s, int value)
{
	int	i;

	i = 0;
	while (i < s->size_a)
	{
		if (s->a[i] == value)
			return (0);
		i++;
	}
	s->a[s->size_a++] = value;
	return (1);
}

int	parse_input(int argc, char **argv, t_stack *s, int *bench, int *strategy)
{
	int		i;
	int		value;
	const char	*p;
	char		buffer[64];
	int		len;

	i = 1;
	while (i < argc)
	{
		if (str_equal(argv[i], "--bench"))
			*bench = 1;
		else if (str_equal(argv[i], "--simple"))
			*strategy = SIMPLE;
		else if (str_equal(argv[i], "--medium"))
			*strategy = MEDIUM;
		else if (str_equal(argv[i], "--complex"))
			*strategy = COMPLEX;
		else if (str_equal(argv[i], "--adaptive"))
			*strategy = ADAPTIVE;
		else
		{
			p = argv[i];
			while (*p)
			{
				while (is_space(*p))
					p++;
				if (!*p)
					break ;
				len = 0;
				while (p[len] && !is_space(p[len]))
					len++;
				if (len >= 64)
					return (0);
				value = 0;
				{ int k = 0; while (k < len) { buffer[k] = p[k]; k++; } }
				buffer[len] = '\0';
				if (!parse_number(buffer, &value)
					|| !append_value(s, value))
					return (0);
				p += len;
			}
		}
		i++;
	}
	return (1);
}

void	free_stack(t_stack *s)
{
	free(s->a);
	free(s->b);
	s->a = NULL;
	s->b = NULL;
}

static void	swap_top(int *a, int size)
{
	int	tmp;

	if (size < 2)
		return ;
	tmp = a[0];
	a[0] = a[1];
	a[1] = tmp;
}

static void	rotate_up(int *a, int size)
{
	int	first;
	int	i;

	if (size < 2)
		return ;
	first = a[0];
	i = 0;
	while (i < size - 1)
	{
		a[i] = a[i + 1];
		i++;
	}
	a[size - 1] = first;
}

static void	rotate_down(int *a, int size)
{
	int	last;
	int	i;

	if (size < 2)
		return ;
	last = a[size - 1];
	i = size - 1;
	while (i > 0)
	{
		a[i] = a[i - 1];
		i--;
	}
	a[0] = last;
}

static void	push_value(int *from, int *from_size, int *to, int *to_size)
{
	int	i;

	if (*from_size == 0)
		return ;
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

static void	emit(t_stack *s, int op, const char *name)
{
	s->ops[op]++;
	putstr_fd(name, 1);
	putstr_fd("\n", 1);
}

static void	op_sa(t_stack *s) { swap_top(s->a, s->size_a); emit(s, SA, "sa"); }
static void	op_pa(t_stack *s)
{
	if (s->size_b == 0) return ;
	push_value(s->b, &s->size_b, s->a, &s->size_a);
	emit(s, PA, "pa");
}
static void	op_pb(t_stack *s)
{
	if (s->size_a == 0) return ;
	push_value(s->a, &s->size_a, s->b, &s->size_b);
	emit(s, PB, "pb");
}
static void	op_ra(t_stack *s) { rotate_up(s->a, s->size_a); emit(s, RA, "ra"); }
static void	op_rb(t_stack *s) { rotate_up(s->b, s->size_b); emit(s, RB, "rb"); }
static void	op_rra(t_stack *s) { rotate_down(s->a, s->size_a); emit(s, RRA, "rra"); }
static void	top_rrb(t_stack *s) { rotate_down(s->b, s->size_b); emit(s, RRB, "rrb"); }
static int	is_sorted(t_stack *s)
{
	int	i;

	i = 0;
	while (i < s->size_a - 1)
	{
		if (s->a[i] > s->a[i + 1])
			return (0);
		i++;
	}
	return (1);
}

void	sort_three(t_stack *s)
{
	if (s->size_a < 2 || is_sorted(s)) return ;
	if (s->size_a == 2)
	{
		if (s->a[0] > s->a[1]) op_sa(s);
		return ;
	}
	if (s->a[0] > s->a[1] && s->a[1] < s->a[2]
		&& s->a[0] < s->a[2]) op_sa(s);
	else if (s->a[0] > s->a[1] && s->a[1] > s->a[2])
	{
		op_sa(s);
		op_rra(s);
	}
	else if (s->a[0] > s->a[1] && s->a[0] > s->a[2]) op_ra(s);
	else if (s->a[0] < s->a[1] && s->a[0] < s->a[2])
	{
		op_sa(s);
		op_ra(s);
	}
	else op_rra(s);
}

static int	find_min_pos(t_stack *s)
{
	int	i;
	int	pos;

	i = 1;
	pos = 0;
	while (i < s->size_a)
	{
		if (s->a[i] < s->a[pos]) pos = i;
		i++;
	}
	return (pos);
}

static int	find_max_pos(t_stack *s)
{
	int	i;
	int	pos;

	i = 1;
	pos = 0;
	while (i < s->size_b)
	{
		if (s->b[i] > s->b[pos]) pos = i;
		i++;
	}
	return (pos);
}

static void	bring_a_pos(t_stack *s, int pos)
{
	if (pos <= s->size_a / 2)
		while (pos-- > 0) op_ra(s);
	else
		while (pos++ < s->size_a) op_rra(s);
}

static void	bring_b_pos(t_stack *s, int pos)
{
	if (pos <= s->size_b / 2)
		while (pos-- > 0) op_rb(s);
	else
		while (pos++ < s->size_b) top_rrb(s);
}

void	sort_simple(t_stack *s)
{
	while (s->size_a > 3)
	{
		bring_a_pos(s, find_min_pos(s));
		op_pb(s);
	}
	sort_three(s);
	while (s->size_b > 0) op_pa(s);
}

static int	find_chunk_pos(t_stack *s, int low, int high)
{
	int	i;

	i = 0;
	while (i < s->size_a)
	{
		if (s->a[i] >= low && s->a[i] < high) return (i);
		i++;
	}
	return (-1);
}

void	sort_medium(t_stack *s)
{
	int	chunks;
	int	chunk_size;
	int	c;
	int	low;
	int	high;
	int	pos;

	chunks = 1;
	while (chunks * chunks < s->rank) chunks++;
	chunk_size = (s->rank + chunks - 1) / chunks;
	c = 0;
	while (c < chunks)
	{
		low = c * chunk_size;
		high = low + chunk_size;
		while ((pos = find_chunk_pos(s, low, high)) >= 0)
		{
			bring_a_pos(s, pos);
			op_pb(s);
			if (s->b[0] < low + chunk_size / 2 && s->size_b > 1)
				op_rb(s);
		}
		c++;
	}
	while (s->size_b > 0)
	{
		bring_b_pos(s, find_max_pos(s));
		op_pa(s);
	}
}

void	sort_complex(t_stack *s)
{
	int	max_bits;
	int	bit;
	int	i;
	int	count;

	max_bits = 0;
	while ((s->rank - 1) >> max_bits) max_bits++;
	bit = 0;
	while (bit < max_bits)
	{
		count = s->size_a;
		i = 0;
		while (i < count)
		{
			if (((s->a[0] >> bit) & 1) == 0) op_pb(s);
			else op_ra(s);
			i++;
		}
		while (s->size_b > 0) op_pa(s);
		bit++;
	}
}

void	index_stack(t_stack *s)
{
	int	*i_values;
	int	i;
	int	j;
	int	tmp;

	i_values = malloc(sizeof(int) * s->size_a);
	if (!i_values) exit(1);
	i = 0;
	while (i < s->size_a)
	{
		i_values[i] = s->a[i];
		i++;
	}
	i = 1;
	while (i < s->size_a)
	{
		tmp = i_values[i];
		j = i - 1;
		while (j >= 0 && i_values[j] > tmp)
		{
			i_values[j + 1] = i_values[j];
			j--;
		}
		i_values[j + 1] = tmp;
		i++;
	}
	i = 0;
	while (i < s->size_a)
	{
		j = 0;
		while (j < s->size_a && s->a[i] != i_values[j]) j++;
		s->a[i] = j;
		i++;
	}
	s->rank = s->size_a;
	free(i_values);
}

double	compute_disorder(t_stack *s)
{
	long long	mistakes;
	long long	pairs;
	int			i;
	int			j;

	mistakes = 0;
	pairs = 0;
	i = 0;
	while (i < s->size_a)
	{
		j = i + 1;
		while (j < s->size_a)
		{
			pairs++;
			if (s->a[i] > s->a[j]) mistakes++;
			j++;
		}
		i++;
	}
	if (pairs == 0) return (0.0);
	return ((double)mistakes / (double)pairs);
}

static void	put_number_fd(long long n, int fd)
{
	char	buf[32];
	int		i;
	int		neg;

	i = 0;
	neg = (n < 0);
	if (neg) n = -n;
	do { buf[i++] = (char)('0' + n % 10); n /= 10; } while (n > 0);
	if (neg) buf[i++] = '-';
	while (i > 0) write(fd, &buf[--i], 1);
}

void	print_bench(t_stack *s, double disorder, int strategy, int selected)
{
	const char	*names[4] = {"Simple", "Medium", "Complex", "Adaptive"};
	const char	*complexities[4] = {"O(n^2)", "O(n*sqrt(n))", "O(n log n)", "adaptive"};
	const char	*ops[11] = {"sa", "sb", "ss", "pa", "pb", "ra", "rb", "rr", "rra", "rrb", "rrr"};
	long long	total;
	long long	hundredths;
	int			i;

	hundredths = (long long)(disorder * 10000.0 + 0.5);
	putstr_fd("[bench] Disorder: ", 2);
	put_number_fd(hundredths / 100, 2);
	putstr_fd(".", 2);
	if (hundredths % 100 < 10) putstr_fd("0", 2);
	put_number_fd(hundredths % 100, 2);
	putstr_fd("%\n[bench] Strategy: ", 2);
	putstr_fd(names[strategy], 2);
	if (strategy == ADAPTIVE)
	{
		putstr_fd(" -> ", 2);
		putstr_fd(names[selected], 2);
	}
	putstr_fd(" (", 2);
	putstr_fd(complexities[selected], 2);
	putstr_fd(")\n", 2);
	total = 0;
	i = 0;
	while (i < 11) total += s->ops[i++];
	putstr_fd("[bench] Total operations: ", 2);
	put_number_fd(total, 2);
	putstr_fd("\n", 2);
	i = 0;
	while (i < 11)
	{
		putstr_fd("[bench] ", 2);
		putstr_fd(ops[i], 2);
		putstr_fd(": ", 2);
		put_number_fd(s->ops[i], 2);
		putstr_fd("\n", 2);
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_stack	s;
	int		bench;
	int		strategy;
	int		selected;
	int		arg_chars;
	int		k;
	double	disorder;

	if (argc == 1) return (0);
	s = (t_stack){0};
	arg_chars = 1;
	k = 1;
	while (k < argc) { arg_chars += str_length(argv[k]) + 1; k++; }
	s.capacity = arg_chars;
	s.a = malloc(sizeof(int) * s.capacity);
	s.b = malloc(sizeof(int) * s.capacity);
	if (!s.a || !s.b) return (free_stack(&s), 1);
	bench = 0;
	strategy = ADAPTIVE;
	if (!parse_input(argc, argv, &s, &bench, &strategy))
		return (free_stack(&s), write_error(), 1);
	if (s.size_a == 0) return (free_stack(&s), 0);
	disorder = compute_disorder(&s);
	index_stack(&s);
	selected = strategy;
	if (strategy == ADAPTIVE)
	{
		if (disorder < 0.2) selected = SIMPLE;
		else if (disorder < 0.5) selected = MEDIUM;
		else selected = COMPLEX;
	}
	if (!is_sorted(&s))
	{
		if (selected == SIMPLE) sort_simple(&s);
		else if (selected == MEDIUM) sort_medium(&s);
		else sort_complex(&s);
	}
	if (bench) print_bench(&s, disorder, strategy, selected);
	free_stack(&s);
	return (0);
}
