/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nukanjan <nukanjan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:01:34 by nukanjan          #+#    #+#             */
/*   Updated: 2026/12/27 17:01:35 by nukanjan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_space(char c)
{
	return (c == ' ' || (c >= '\t' && c <= '\r'));
}

static int	parse_number(const char *str, int *value)
{
	long long	n;
	int			sign;

	n = 0;
	sign = 1;
	if (*str == '+' || *str == '-')
		if (*str++ == '-')
			sign = -1;
	if (!*str)
		return (0);
	while (*str)
	{
		if (*str < '0' || *str > '9')
			return (0);
		n = n * 10 + (*str++ - '0');
		if ((sign == 1 && n > INT_MAX) || (sign == -1 && n > 2147483648LL))
			return (0);
	}
	*value = (int)(n * sign);
	return (1);
}

static int	add_value(t_stack *s, int value)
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

static int	copy_token(const char *arg, char *token)
{
	int	len;
	int	i;

	len = 0;
	while (arg[len] && !is_space(arg[len]))
		len++;
	if (len >= 32)
		return (0);
	i = 0;
	while (i < len)
	{
		token[i] = arg[i];
		i++;
	}
	token[len] = '\0';
	return (len);
}

int	parse_values(const char *arg, t_stack *s)
{
	char	token[32];
	int		len;
	int		value;

	while (is_space(*arg))
		arg++;
	if (!*arg)
		return (0);
	while (*arg)
	{
		len = copy_token(arg, token);
		if (!len)
			return (0);
		if (!parse_number(token, &value) || !add_value(s, value))
			return (0);
		arg += len;
		while (is_space(*arg))
			arg++;
	}
	return (1);
}
