/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 17:04:25 by shur              #+#    #+#             */
/*   Updated: 2026/12/27 22:21:21 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	add_number(const char *str, t_stack *s)
{
	int	num;

	if (!parse_int(str, &num))
		return (0);
	if (stack_contains(s, num))
		return (0);
	if (!stack_insert(num, s))
		return (0);
	return (1);
}

int	fill_stack(t_stack *s, int count, char **args)
{
	int	i;

	i = 0;
	while (i < count)
	{
		if (!add_number(args[i], s))
			return (0);
		i++;
	}
	return (1);
}
