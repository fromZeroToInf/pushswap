/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_meta_ops.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 10:02:55 by shur              #+#    #+#             */
/*   Updated: 2027/01/01 14:04:11 by stikhomi         ###   ########.fr       */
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

t_ps	*stack_create_both(int capacity)
{
	t_ps	*ps;
	t_stack	*a;
	t_stack	*b;

	ps = malloc(sizeof(t_ps));
	if (!ps)
		return (NULL);
	a = stack_create(capacity);
	b = stack_create(capacity);
	ps->a = a;
	ps->b = b;
	if (!(ps->a) || !(ps->b))
	{
		stack_free_all(ps);
		return (NULL);
	}
	ps->strategy = NO_STRATEGY;
	ps->bench = 0;
	ft_bzero(ps->op_count, sizeof(ps->op_count));
	return (ps);
}

int	stack_insert(int num, t_stack *s)
{
	if (s->size >= s->capacity)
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

void	stack_free_all(t_ps *ps)
{
	if (!ps)
		return ;
	if ((ps->a))
		stack_free(ps->a);
	if ((ps->b))
		stack_free(ps->b);
	free(ps);
}
