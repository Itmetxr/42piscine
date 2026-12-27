/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_options.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nukanjan <nukanjan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:29 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 18:48:25 by nukanjan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	str_equal(const char *a, const char *b)
{
	while (*a && *a == *b)
	{
		a++;
		b++;
	}
	return (*a == *b);
}

static int	set_option(const char *arg, int *bench, int *strategy)
{
	if (str_equal(arg, "--bench"))
		*bench = 1;
	else if (str_equal(arg, "--simple"))
		*strategy = SIMPLE;
	else if (str_equal(arg, "--medium"))
		*strategy = MEDIUM;
	else if (str_equal(arg, "--complex"))
		*strategy = COMPLEX;
	else if (str_equal(arg, "--adaptive"))
		*strategy = ADAPTIVE;
	else
		return (0);
	return (1);
}

int	parse_input(int argc, char **argv, t_stack *s, int *bench, int *strategy)
{
	int	i;
	int	capacity;

	capacity = 0;
	i = 1;
	while (i < argc)
		capacity += (int)str_length(argv[i++]) + 1;
	s->capacity = capacity;
	s->a = malloc(sizeof(int) * capacity);
	s->b = malloc(sizeof(int) * capacity);
	if (!s->a || !s->b)
		return (0);
	*bench = 0;
	i = 1;
	while (i < argc)
	{
		if (!set_option(argv[i], bench, strategy)
			&& !parse_values(argv[i], s))
			return (0);
		i++;
	}
	return (1);
}

int	str_length(const char *str)
{
	int	len;

	len = 0;
	while (str[len])
		len++;
	return (len);
}
