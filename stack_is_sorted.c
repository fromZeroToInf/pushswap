/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_is_sorted.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 23:55:36 by shur              #+#    #+#             */
/*   Updated: 2027/01/02 14:15:37 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_is_sorted(t_stack *s)
{
	int	tmp;
	int	i;
	int	*arr;

	if (s->size < 2)
		return (1);
	arr = s->arr;
	tmp = arr[s->head];
	i = 1;
	while (i < s->size)
	{
		if (tmp > arr[stack_get_pos(s, i)])
			return (0);
		tmp = arr[stack_get_pos(s, i)];
		i++;
	}
	return (1);
}
