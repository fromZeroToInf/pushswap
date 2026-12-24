/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_get_index.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 18:36:46 by shur              #+#    #+#             */
/*   Updated: 2026/12/24 18:55:29 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

size_t	stack_get_top(t_stack *s)
{
	return (s->head);
}

size_t	stack_get_pos(t_stack *s, size_t idx)
{
	return ((s->head + idx) % s->capacity);
}

size_t	stack_get_last(t_stack *s)
{
	return ((s->head + s->size - 1) % s->capacity);
}

size_t	stack_get_free_pos(t_stack *s)
{
	return ((s->head + s->size) % s->capacity);
}
