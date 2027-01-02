/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 16:59:29 by shur              #+#    #+#             */
/*   Updated: 2027/01/02 14:14:15 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf/libft/libft.h"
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

static int	parse_strats(const char *str)
{
	const char	*strats[5];
	int			i;

	strats[0] = "--adaptive";
	strats[1] = "--simple";
	strats[2] = "--medium";
	strats[3] = "--complex";
	strats[4] = "--bench";
	i = 0;
	while (i < 5)
	{
		if (ft_strncmp(str, strats[i], ft_strlen(strats[i]) + 1) == 0)
			break ;
		i++;
	}
	if (i == 5)
		return (-1);
	return (i);
}

int	parse_flags_ps(int argc, char **args, t_ps *ps)
{
	int	strat;
	int	i;

	i = 1;
	while (i < argc && ft_strncmp(args[i], "--", 2) == 0)
	{
		strat = parse_strats(args[i]);
		if (strat == 4)
			ps->bench = 1;
		else if (strat == -1 || ps->strategy != NO_STRATEGY)
			return (0);
		else
			ps->strategy = strat;
		i++;
	}
	if (ps->strategy == NO_STRATEGY)
		ps->strategy = ADAPTIVE;
	return (i);
}
