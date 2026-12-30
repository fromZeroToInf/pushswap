/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parser2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 09:23:53 by shur              #+#    #+#             */
/*   Updated: 2026/12/13 21:02:06 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

void	write_parse_rules(t_parse_rules *t, int num, int state)
{
	if (state == '0')
		t->fill_zero = num;
	else if (state == '#')
		t->hash = num;
	else if (state == '-')
		t->left_side = num;
	else if (state == '.')
		t->precision = num;
	else if (state == '+')
		t->sign = num;
	else if (state == 'c' || state == 's' || state == 'p' || state == 'd'
		|| state == 'i' || state == 'u' || state == 'x' || state == 'X')
		t->type = num;
	else if (state == 'w')
		t->width = num;
	else if (state == ' ')
		t->whitespace = num;
	else if (state == 'e')
		t->error = num;
	else if (state == '%')
		t->percent = num;
	else
		return ;
}

t_parse_rules	*create_t_parse_rules(void)
{
	t_parse_rules	*t;

	t = malloc(sizeof(t_parse_rules));
	if (!t)
		return (NULL);
	t->error = 0;
	t->fill_zero = 0;
	t->hash = 0;
	t->left_side = 0;
	t->percent = 0;
	t->precision = -1;
	t->sign = 0;
	t->type = 0;
	t->whitespace = 0;
	t->width = 0;
	return (t);
}

int	in_set(char c, char *set)
{
	while (*set)
	{
		if (*set == c)
			return (*set);
		set++;
	}
	return (0);
}

int	ft_atoi_printf(const char *nptr)
{
	size_t	i;
	size_t	res;

	i = 0;
	res = 0;
	while (nptr[i] == '0')
		i++;
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		res = res * 10 + nptr[i] - '0';
		i++;
	}
	return (res);
}

int	is_negative(long val)
{
	if (val < 0)
		return (1);
	return (0);
}
