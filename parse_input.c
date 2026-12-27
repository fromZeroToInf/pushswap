/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 16:59:29 by shur              #+#    #+#             */
/*   Updated: 2026/12/27 22:21:25 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	parse_int(const char *str, int *out)
{
	long	sign;
	long	num;

	num = 0;
	sign = 1;
	if (*str == '+' || *str == '-')
	{
		if (*str == '-')
			sign = -sign;
		str++;
	}
	if (*str < '0' || *str > '9')
		return (0);
	while (*str >= '0' && *str <= '9')
	{
		num = num * 10 + *str - '0';
		if (num * sign > INT_MAX || num * sign < INT_MIN)
			return (0);
		str++;
	}
	if (*str != 0)
		return (0);
	*out = (int)(num * sign);
	return (1);
}

int	stack_contains(t_stack *s, int num)
{
	int	*arr;
	int	i;

	i = 0;
	arr = s->arr;
	while (i < s->size)
	{
		if (arr[stack_get_pos(s, i)] == num)
			return (1);
		i++;
	}
	return (0);
}
