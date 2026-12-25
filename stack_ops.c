/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_ops.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 10:28:13 by shur              #+#    #+#             */
/*   Updated: 2026/12/25 13:13:43 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

void	swap(t_stack *a)
{
	ssize_t	tmp;

	if (!a || a->size < 2)
		return ;
	tmp = (a->arr)[a->head];
	(a->arr)[a->head] = (a->arr)[stack_get_pos(a, 1)];
	(a->arr)[stack_get_pos(a, 1)] = tmp;
}

void	push(t_stack *dest, t_stack *src)
{
	size_t	new_idx;

	if (!src || src->size == 0 || !dest)
		return ;
	if (dest->size >= dest->capacity)
		return ;
	new_idx = stack_get_pos(dest, -1);
	dest->arr[new_idx] = src->arr[src->head];
	dest->head = new_idx;
	src->head = stack_get_pos(src, 1);
	dest->size += 1;
	src->size -= 1;
}

void	rotate(t_stack *s)
{
	if (!s || s->size < 2)
		return ;
	s->arr[stack_get_free_pos(s)] = s->arr[s->head];
	s->head = stack_get_pos(s, 1);
}

void	reverse_rotate(t_stack *s)
{
	if (!s || s->size < 2)
		return ;
	s->arr[stack_get_pos(s, -1)] = s->arr[stack_get_last(s)];
	s->head = stack_get_pos(s, -1);
}
