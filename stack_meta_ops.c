/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_meta_ops.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 10:02:55 by shur              #+#    #+#             */
/*   Updated: 2026/12/25 16:19:02 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*stack_create(int capacity)
{
	int		*arr;
	t_stack	*stack;

	arr = malloc(sizeof(int) * capacity);
	if (!arr)
		return (NULL);
	stack = malloc(sizeof(t_stack));
	if (!stack)
	{
		free(arr);
		return (NULL);
	}
	stack->arr = arr;
	stack->head = 0;
	stack->size = 0;
	stack->capacity = capacity;
	return (stack);
}

int	stack_insert(int num, t_stack *s)
{
	if (s->size > s->capacity)
		return (0);
	(s->arr)[stack_get_free_pos(s)] = num;
	s->size += 1;
	return (1);
}

void	stack_free(t_stack *t)
{
	if (!t)
		return ;
	free(t->arr);
	free(t);
}
